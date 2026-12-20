#!/usr/bin/env python3
"""Offline, spoiler-aware practice coach. No automatic official judging."""

import argparse
from datetime import date, timedelta
import json
import os
from pathlib import Path
import shutil
import subprocess
import tempfile


ROOT = Path(__file__).resolve().parent
RESULTS = ("solved", "hinted", "editorial", "failed")


def load_catalog():
    with (ROOT / "cards.json").open(encoding="utf-8") as handle:
        return json.load(handle)


def fresh_state():
    return {"version": 1, "attempts": [], "cards": {}}


def load_state(path):
    if not path.exists():
        return fresh_state()
    with path.open(encoding="utf-8") as handle:
        state = json.load(handle)
    if (
        not isinstance(state, dict)
        or state.get("version") != 1
        or not isinstance(state.get("attempts"), list)
        or not isinstance(state.get("cards"), dict)
    ):
        raise ValueError("Unsupported or damaged progress file; preserve it before repairing.")
    required = {"hint_level", "help_pending", "streak", "due", "last_clean"}
    for card_id, progress in state["cards"].items():
        if not isinstance(progress, dict) or not required.issubset(progress):
            raise ValueError("Damaged progress for card: " + card_id)
        if (
            type(progress["hint_level"]) is not int
            or not 0 <= progress["hint_level"] <= 3
            or type(progress["streak"]) is not int
            or not 0 <= progress["streak"] <= 3
            or type(progress["help_pending"]) is not bool
        ):
            raise ValueError("Invalid progress values for card: " + card_id)
        for field in ("due", "last_clean"):
            if progress[field] is not None:
                if not isinstance(progress[field], str):
                    raise ValueError("Invalid progress date for card: " + card_id)
                date.fromisoformat(progress[field])
    for attempt in state["attempts"]:
        if (
            not isinstance(attempt, dict)
            or not isinstance(attempt.get("card"), str)
            or attempt.get("result") not in RESULTS
            or not isinstance(attempt.get("date"), str)
        ):
            raise ValueError("Damaged attempt history; preserve it before repairing.")
        date.fromisoformat(attempt["date"])
    return state


def save_state(path, state):
    # Replacement is atomic; malformed existing progress is never reset silently.
    with tempfile.NamedTemporaryFile(
        mode="w", encoding="utf-8", dir=path.parent, prefix=path.name + ".", delete=False
    ) as handle:
        temporary = Path(handle.name)
        try:
            json.dump(state, handle, indent=2)
            handle.write("\n")
        except Exception:
            temporary.unlink()
            raise
    try:
        os.replace(temporary, path)
    finally:
        if temporary.exists():
            temporary.unlink()


def progress_for(state, card_id):
    return state["cards"].setdefault(
        card_id,
        {"hint_level": 0, "help_pending": False, "streak": 0, "due": None, "last_clean": None},
    )


def due_cards(state, today):
    return sorted(
        (
            (progress["due"], card_id)
            for card_id, progress in state["cards"].items()
            if progress["due"] is not None and progress["due"] <= today.isoformat()
        )
    )


def record_attempt(state, card_id, result, minutes, notes, today):
    progress = progress_for(state, card_id)
    helped_today = any(
        attempt["card"] == card_id and attempt["date"] == today.isoformat()
        and attempt["result"] in ("hinted", "editorial")
        for attempt in state["attempts"]
    )
    effective = (
        "hinted" if result == "solved" and (progress["help_pending"] or helped_today)
        else result
    )
    if effective == "solved":
        if progress["streak"] == 0:
            progress["streak"] = 1
            progress["last_clean"] = today.isoformat()
            progress["due"] = (today + timedelta(days=2)).isoformat()
        elif progress["due"] is not None and today.isoformat() >= progress["due"]:
            progress["streak"] += 1
            progress["last_clean"] = today.isoformat()
            progress["due"] = (
                None if progress["streak"] == 3
                else (today + timedelta(days=3)).isoformat()
            )
        # Early repetitions are logged but do not advance or postpone a review.
    else:
        progress["streak"] = 0
        progress["last_clean"] = None
        progress["due"] = (today + timedelta(days=1)).isoformat()
    state["attempts"].append(
        {
            "card": card_id, "date": today.isoformat(), "result": effective,
            "reported_result": result, "minutes": minutes, **notes,
        }
    )
    progress["hint_level"] = 0
    progress["help_pending"] = False
    return effective


def problem_url(cpid):
    return "https://usaco.org/index.php?page=viewproblem2&cpid=" + str(cpid)


def show_card(card):
    print(card["id"] + ": " + card["title"])
    print(problem_url(card["cpid"]))
    print("Before coding: restate, make a tiny case, write brute force, find repeated work.")


def compile_cpp(source, output):
    compiler = shutil.which("c++") or shutil.which("g++")
    if compiler is None:
        raise ValueError("No C++ compiler found. Install a C++17 compiler before checking.")
    result = subprocess.run(
        [compiler, "-std=c++17", "-O2", "-Wall", "-Wextra", "-pedantic", str(source), "-o", str(output)],
        capture_output=True, text=True, timeout=60,
    )
    if result.stderr:
        print(result.stderr, end="")
    if result.returncode != 0:
        raise ValueError("Compilation failed.")


def check_cpp(args):
    source = args.source.resolve()
    input_text = args.input.read_text(encoding="utf-8")
    expected = args.expected.read_text(encoding="utf-8")
    with tempfile.TemporaryDirectory(prefix="silver-check-") as directory:
        executable = Path(directory) / "solution"
        compile_cpp(source, executable)
        result = subprocess.run(
            [str(executable)], input=input_text, capture_output=True,
            text=True, timeout=args.timeout, cwd=directory,
        )
        if result.stderr:
            print("Program stderr:\n" + result.stderr)
        if result.returncode != 0:
            raise ValueError("Program exited with code " + str(result.returncode))
        if result.stdout.split() != expected.split():
            print("Expected:\n" + expected)
            print("Actual:\n" + result.stdout)
            raise ValueError("Local test failed.")
        print("Local test passed (whitespace-insensitive). This is not official judging.")


def positive_int(value):
    number = int(value)
    if number <= 0:
        raise argparse.ArgumentTypeError("Must be positive.")
    return number


def nonempty(value):
    if not value.strip():
        raise argparse.ArgumentTypeError("Write a concrete reflection, not an empty note.")
    return value.strip()


def parser_for(catalog):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--state", type=Path, default=ROOT / ".progress.json")
    commands = parser.add_subparsers(dest="command", required=True)
    ids = [card["id"] for card in catalog["cards"]]
    for command in ("next", "review", "status"):
        commands.add_parser(command)
    show = commands.add_parser("show")
    show.add_argument("card", choices=ids)
    show.add_argument("--explain", action="store_true")
    hint = commands.add_parser("hint")
    hint.add_argument("card", choices=ids)
    log = commands.add_parser("log")
    log.add_argument("card", choices=ids)
    log.add_argument("--result", choices=RESULTS, required=True)
    log.add_argument("--minutes", type=positive_int, required=True)
    for field in ("cue", "invariant", "complexity", "mistake"):
        log.add_argument("--" + field, type=nonempty, required=True)
    mock = commands.add_parser("mock")
    mock.add_argument("number", type=int, choices=[item["id"] for item in catalog["mocks"]])
    check = commands.add_parser("check", help="Compile and compare one stdin/stdout test.")
    check.add_argument("source", type=Path)
    check.add_argument("--input", type=Path, required=True)
    check.add_argument("--expected", type=Path, required=True)
    check.add_argument("--timeout", type=positive_int, default=3)
    return parser


def main(argv=None):
    catalog = load_catalog()
    parser = parser_for(catalog)
    args = parser.parse_args(argv)
    try:
        if args.command == "check":
            check_cpp(args)
            return 0
        if args.command == "mock":
            mock = next(item for item in catalog["mocks"] if item["id"] == args.number)
            print(mock["title"] + " - blind mock, reserve four hours")
            for problem in mock["problems"]:
                print(problem["title"] + ": " + problem_url(problem["cpid"]))
            print("No hints/AI/editorials. Record actual judge results; review only after the timer.")
            return 0

        state = load_state(args.state)
        cards = {card["id"]: card for card in catalog["cards"]}
        unknown = set(state["cards"]) - set(cards)
        unknown.update(attempt["card"] for attempt in state["attempts"] if attempt["card"] not in cards)
        if unknown:
            raise ValueError("Progress refers to unknown cards: " + ", ".join(sorted(unknown)))
        today = date.today()
        if args.command == "show":
            card = cards[args.card]
            if args.explain:
                progress_for(state, args.card)["help_pending"] = True
                save_state(args.state, state)
                show_card(card)
                for field in ("explanation", "trap", "transfer", "guide"):
                    print("\n" + field.capitalize() + ": " + card[field])
            else:
                show_card(card)
        elif args.command == "hint":
            progress = progress_for(state, args.card)
            progress["hint_level"] = min(3, progress["hint_level"] + 1)
            progress["help_pending"] = True
            save_state(args.state, state)
            print("Hint " + str(progress["hint_level"]) + "/3: "
                  + cards[args.card]["hints"][progress["hint_level"] - 1])
            print("Help recorded for the next logged attempt. Reconstruct the model before coding.")
        elif args.command == "log":
            notes = {field: getattr(args, field) for field in ("cue", "invariant", "complexity", "mistake")}
            effective = record_attempt(
                state, args.card, args.result, args.minutes, notes, today,
            )
            save_state(args.state, state)
            progress = state["cards"][args.card]
            print("Recorded: " + effective + " (self-reported; not judge-verified)")
            if effective != args.result:
                print("Help is pending or was logged today; this is not an independent solve.")
            print("Spaced independent solves: " + str(progress["streak"]) + "/3")
            print("Next review: " + (progress["due"] or "mastered"))
        elif args.command == "review":
            due = due_cards(state, today)
            if not due:
                print("No reviews due today. Use next for new practice.")
            for due_date, card_id in due:
                print(due_date + " - " + card_id + ": " + cards[card_id]["title"])
        elif args.command == "next":
            due = due_cards(state, today)
            if due:
                print("Due re-solve: start from a blank file without help.")
                show_card(cards[due[0][1]])
            else:
                attempted = {attempt["card"] for attempt in state["attempts"]}
                unseen = next((card for card in catalog["cards"] if card["id"] not in attempted), None)
                if unseen:
                    show_card(unseen)
                else:
                    print("All cards attempted. Follow docs/plan.md for mocks and postmortems.")
                    upcoming = sorted(
                        (p["due"], card_id) for card_id, p in state["cards"].items()
                        if p["due"] is not None
                    )
                    if upcoming:
                        print("Next scheduled review: " + upcoming[0][0] + " - " + upcoming[0][1])
        elif args.command == "status":
            for card_id in cards:
                progress = state["cards"].get(card_id)
                if progress is None:
                    print(card_id + ": not started")
                else:
                    label = "mastered" if progress["streak"] == 3 else str(progress["streak"]) + "/3"
                    print(card_id + ": " + label + "; due " + (progress["due"] or "-")
                          + ("; help pending" if progress["help_pending"] else ""))
            print(str(len(state["attempts"])) + " attempts logged; mastery is self-reported.")
        return 0
    except (OSError, ValueError, subprocess.TimeoutExpired) as error:
        parser.exit(1, "Error: " + str(error) + "\n")


if __name__ == "__main__":
    raise SystemExit(main())
