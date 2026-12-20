from datetime import date, timedelta
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import trainer


class ProgressTests(unittest.TestCase):
    def setUp(self):
        self.state = trainer.fresh_state()
        self.today = date(2027, 1, 1)
        self.notes = {
            "cue": "fixed queries", "invariant": "correct interval",
            "complexity": "O(N log N)", "mistake": "endpoint",
        }

    def record(self, result, day=0):
        return trainer.record_attempt(
            self.state, "haybales", result, 30, self.notes,
            self.today + timedelta(days=day),
        )

    def test_help_and_same_day_memory_cannot_count_as_independent(self):
        trainer.progress_for(self.state, "haybales")["help_pending"] = True
        self.assertEqual(self.record("solved"), "hinted")
        self.assertEqual(self.record("solved"), "hinted")
        self.assertEqual(self.state["cards"]["haybales"]["streak"], 0)
        self.assertEqual(self.record("solved", 1), "solved")
        self.assertEqual(self.state["cards"]["haybales"]["streak"], 1)

    def test_mastery_requires_spaced_solves_and_early_attempts_do_not_postpone(self):
        self.record("solved")
        self.record("solved")
        self.record("solved", 1)
        progress = self.state["cards"]["haybales"]
        self.assertEqual(progress["streak"], 1)
        self.assertEqual(progress["due"], "2027-01-03")
        self.record("solved", 2)
        self.assertEqual(progress["streak"], 2)
        self.assertEqual(progress["due"], "2027-01-06")
        self.record("solved", 4)
        self.assertEqual(progress["due"], "2027-01-06")
        self.record("solved", 5)
        self.assertEqual(progress["streak"], 3)
        self.assertIsNone(progress["due"])

    def test_failure_and_editorial_reset_mastery_and_schedule_tomorrow(self):
        self.record("solved")
        self.record("solved", 2)
        self.record("solved", 5)
        self.record("failed", 6)
        progress = self.state["cards"]["haybales"]
        self.assertEqual(progress["streak"], 0)
        self.assertEqual(progress["due"], "2027-01-08")
        self.record("editorial", 7)
        self.assertEqual(progress["due"], "2027-01-09")
        self.assertEqual(self.record("solved", 7), "hinted")

    def test_due_reviews_sorted_and_overdue_included(self):
        self.record("failed")
        other = trainer.progress_for(self.state, "div7")
        other["due"] = "2027-01-01"
        self.assertEqual(
            trainer.due_cards(self.state, self.today + timedelta(days=1)),
            [("2027-01-01", "div7"), ("2027-01-02", "haybales")],
        )

    def test_atomic_roundtrip_and_invalid_state_not_silently_reset(self):
        self.record("failed")
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / "progress.json"
            trainer.save_state(path, self.state)
            self.assertEqual(trainer.load_state(path), self.state)
            self.assertEqual([p.name for p in Path(directory).iterdir()], ["progress.json"])
            for bad in ('{', '{"version": 99}', '{"version":1,"attempts":[{}],"cards":{}}'):
                path.write_text(bad)
                with self.assertRaises(ValueError):
                    trainer.load_state(path)
                self.assertEqual(path.read_text(), bad)


class CliTests(unittest.TestCase):
    def setUp(self):
        self.directory = tempfile.TemporaryDirectory()
        self.addCleanup(self.directory.cleanup)
        self.state = Path(self.directory.name) / "progress.json"

    def run_cli(self, *args):
        return subprocess.run(
            [sys.executable, str(trainer.ROOT / "trainer.py"), "--state", str(self.state), *args],
            cwd=self.directory.name, capture_output=True, text=True, timeout=10,
        )

    def test_unlabelled_display_is_read_only_and_works_outside_repo(self):
        for args in (("next",), ("show", "convention")):
            result = self.run_cli(*args)
            self.assertEqual(result.returncode, 0, result.stderr)
            self.assertNotIn("Binary search", result.stdout)
            self.assertNotIn("feasible", result.stdout)
        self.assertFalse(self.state.exists())

    def test_hints_reveal_one_at_a_time_and_persist(self):
        card = trainer.load_catalog()["cards"][0]
        for level in (1, 2, 3, 3):
            result = self.run_cli("hint", card["id"])
            self.assertEqual(result.returncode, 0, result.stderr)
            self.assertIn(card["hints"][level - 1], result.stdout)
            for hidden in card["hints"][level:]:
                self.assertNotIn(hidden, result.stdout)
            state = trainer.load_state(self.state)
            self.assertEqual(state["cards"][card["id"]]["hint_level"], level)
            self.assertTrue(state["cards"][card["id"]]["help_pending"])

    def test_explanation_then_log_and_next_review(self):
        result = self.run_cli("show", "haybales", "--explain")
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertIn("Explanation:", result.stdout)
        result = self.run_cli(
            "log", "haybales", "--result", "solved", "--minutes", "40",
            "--cue", "intervals", "--invariant", "bounds",
            "--complexity", "O(N log N)", "--mistake", "excluded endpoint",
        )
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertIn("Recorded: hinted", result.stdout)
        state = trainer.load_state(self.state)
        state["cards"]["haybales"]["due"] = "2000-01-01"
        trainer.save_state(self.state, state)
        result = self.run_cli("next")
        self.assertIn("Due re-solve", result.stdout)
        self.assertIn("Counting Haybales", result.stdout)
        result = self.run_cli("review")
        self.assertIn("2000-01-01", result.stdout)
        result = self.run_cli("status")
        self.assertIn("1 attempts logged", result.stdout)

    def test_invalid_input_does_not_create_progress(self):
        for args in (
            ("show", "../invalid"),
            ("log", "haybales", "--result", "solved", "--minutes", "0"),
            ("log", "haybales", "--result", "solved", "--minutes", "30",
             "--cue", " ", "--invariant", "x", "--complexity", "x", "--mistake", "x"),
        ):
            result = self.run_cli(*args)
            self.assertNotEqual(result.returncode, 0)
        self.assertFalse(self.state.exists())

    def test_finished_practice_reports_upcoming_review_without_spoilers(self):
        state = trainer.fresh_state()
        for card in trainer.load_catalog()["cards"]:
            trainer.record_attempt(
                state, card["id"], "solved", 30,
                {"cue": "x", "invariant": "x", "complexity": "x", "mistake": "x"},
                date.today(),
            )
        trainer.save_state(self.state, state)
        result = self.run_cli("next")
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertIn("All cards attempted", result.stdout)
        self.assertIn("Next scheduled review:", result.stdout)

    def test_unknown_progress_card_is_reported_without_overwriting(self):
        state = trainer.fresh_state()
        trainer.progress_for(state, "unknown")
        trainer.save_state(self.state, state)
        before = self.state.read_text()
        result = self.run_cli("next")
        self.assertEqual(result.returncode, 1)
        self.assertIn("unknown cards", result.stderr)
        self.assertEqual(self.state.read_text(), before)

    def test_mock_preserves_blindness_and_does_not_write_progress(self):
        for number in ("1", "2"):
            result = self.run_cli("mock", number)
            self.assertEqual(result.returncode, 0, result.stderr)
            self.assertEqual(result.stdout.count("viewproblem2&cpid="), 3)
            self.assertNotIn("Explanation:", result.stdout)
        self.assertFalse(self.state.exists())

    def test_corrupt_progress_is_reported_and_preserved(self):
        self.state.write_text("{")
        result = self.run_cli("next")
        self.assertEqual(result.returncode, 1)
        self.assertIn("Error:", result.stderr)
        self.assertEqual(self.state.read_text(), "{")

    def test_catalog_has_staged_coaching_and_mocks_do_not_leak_into_practice(self):
        catalog = trainer.load_catalog()
        ids = [card["id"] for card in catalog["cards"]]
        self.assertEqual(len(ids), len(set(ids)))
        practice = {card["cpid"] for card in catalog["cards"]}
        for card in catalog["cards"]:
            self.assertEqual(len(card["hints"]), 3)
            for field in ("explanation", "trap", "transfer", "guide"):
                self.assertTrue(card[field])
        for mock in catalog["mocks"]:
            self.assertEqual(len(mock["problems"]), 3)
            self.assertFalse(practice & {p["cpid"] for p in mock["problems"]})


if __name__ == "__main__":
    unittest.main()
