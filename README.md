# USACO Silver: the intuition bridge

For a returning Bronze graduate who learned most algorithms a while ago but
is no longer fluent in recalling, applying, or implementing them.
Target: **passing Silver**, not
promotion to Gold or learning all of competitive programming in two weeks.

This is a refresher, not a from-scratch course: rebuild forgotten fundamentals,
then practice recognizing when they apply inside unfamiliar problems.

The goal is to explain and implement a solution to an **unlabelled** problem.
Knowing which template to paste does not count as mastery.

## Start here

Requires Python 3.9+ and a C++17 compiler; no packages or accounts needed for
the local tools. Official practice submission may require a USACO account.

```sh
python3 trainer.py next
python3 trainer.py show haybales
# Open the official link. Work without hints for 20-30 minutes.
python3 trainer.py hint haybales
# Each repeat reveals exactly one additional hint, up to three.
python3 trainer.py show haybales --explain  # Only after a serious attempt.
```

Follow [the 14-day plan](docs/plan.md). Before coding, fill in the
[reasoning worksheet](docs/worksheet.md) in your own notes. Start with the
three short [original drills](drills/README.md) if C++ or basic reasoning is rusty.
Keep solutions in `work/`; `cpp/template.cpp` uses portable standard headers
and standard input/output, including on macOS.

```sh
cp cpp/template.cpp work/haybales.cpp
python3 trainer.py check work/haybales.cpp --input /path/to/input.txt --expected /path/to/output.txt
python3 trainer.py log haybales --result solved --minutes 65 \
  --cue "Many interval queries on fixed positions" \
  --invariant "The two bounds enclose exactly the positions in the interval" \
  --complexity "O(N log N + Q log N)" --mistake "Initially excluded the right endpoint"
python3 trainer.py review
python3 trainer.py status
```

`check` compares one local test (ignoring whitespace); it is **not** an official
judge or a proof of full correctness. Use official practice tests/submissions
when available, plus tiny adversarial cases and a brute-force oracle.
For older problems, follow the statement's file I/O requirements when
submitting; local checks expect stdin/stdout.

## What makes this different

- Twelve verified Silver practice links with original, staged reasoning:
  observation -> representation -> invariant -> algorithm -> complexity.
  `show` and `next` do not reveal technique tags.
- Help is recorded: using a hint or explanation prevents that attempt from
  counting as independent, even if logged as `solved`.
- Spaced re-solves: help/failure schedules tomorrow; an independent solve
  schedules +2 days, the second +3 days. Three independent solves on these
  spaced dates mark a card mastered. Same-day repetitions cannot inflate it;
  a solve after an assisted attempt that day remains assisted.
- Two intact historical three-problem contests reserved for blind mocks.
  No hints or topic labels are provided for mock problems.
- Short derivations, counterexamples, proof prompts, and transfer questions,
  rather than a library of ready-made contest solutions.

```sh
python3 trainer.py mock 1
python3 trainer.py mock 2
python3 -m unittest discover -s tests -v
```

Progress is local, ignored by Git, and stored in `.progress.json` next to the
trainer. Run the trainer from any directory. An optional `--state PATH` before
the subcommand selects a separate learner's progress.

## Expectations and sources

Budget approximately **2 focused hours/day**, with two separate 4-hour mock
blocks. If you have less time, use the cut-down plan rather than rushing all
topics. No plan guarantees passing Silver; difficulty and readiness vary.
Older problems provide an accessible bridge, not a complete forecast of
modern Silver. The mocks deliberately expose harder composition and modelling.

Your January 8-10 target is user-supplied; the exact dates were not independently
verified. Schedule by relative days and confirm the contest window, duration,
eligibility, and rules at [USACO](https://usaco.org/).
Never use this trainer, hints, AI assistance, or outside solutions during a live
contest unless the official rules expressly permit them.

Sources checked December 19, 2026:
[official contest site](https://usaco.org/),
[Silver topic guide](https://usaco.guide/silver), and each linked official
problem page. Topic coverage is not exhaustive. Problem statements, official
editorials, and test data remain on their source sites; they are not copied here.
All local drills and coaching text are original.

## Pushing from a personal GitHub account

Run these commands from this repository. If the personal account is not yet
saved in GitHub CLI, authenticate once with
`gh auth login --hostname github.com --git-protocol https --web`, signing in
as `susanchen33` in the browser.

**One-time setup per clone:** use GitHub CLI credentials for this repository.
The empty entry clears inherited GitHub credential helpers; the second entry
adds GitHub CLI. Both settings are stored locally in `.git/config`.
Do not repeat this setup before every push; `--add` appends another entry.

```sh
git config --local credential.https://github.com.helper ""
git config --local --add credential.https://github.com.helper '!gh auth git-credential'
```

**Before pushing:** ensure the personal account is active. The local helper
does not pin an account; it uses GitHub CLI's active account for `github.com`.

```sh
gh auth switch --hostname github.com --user susanchen33
git push
```

For a new branch without an upstream, use
`git push --set-upstream origin BRANCH_NAME` instead, replacing `BRANCH_NAME`.
Switching accounts affects GitHub CLI for `github.com`, not just this
repository. If needed, switch back afterward with
`gh auth switch --hostname github.com --user <alternative-username>`.

### Commit author name and email

Commit identity is separate from the GitHub account used to push. For future
commits, configure the identity once per clone:

```sh
git config --local user.name "Susan Chen"
git config --local user.email "YOUR_PERSONAL_GITHUB_EMAIL"
```

Replace the email placeholder with an email verified on the personal GitHub
account, or that account's private `noreply` email from **GitHub Settings →
Emails**, so GitHub can attribute the commits to it. These settings apply only
to this repository and do not change existing commits.

To update the most recent commit **only if it has not been pushed**, set the
identity above first, then run:

```sh
git commit --amend --reset-author --no-edit
```

This replaces the author and committer identities with the current configuration
and resets the author date, while preserving the commit message. Any staged
changes will also be included; inspect `git status` first.
Changing older or already-pushed commits requires rewriting history; coordinate
with collaborators before doing so on a shared branch.
