# Fourteen days: practice discovery, not topic completion

The goal is passing Silver: independently reasoning through and correctly
solving Silver-level problems, not earning promotion to Gold.

You have learned most algorithms before, but time away has made them rusty.
Treat this as reactivation rather than a first course or a test of what you
still remember. Separate forgotten mechanics from difficulty finding a model.

Start Day 1 fourteen days before the chosen contest start. The days below are
a training sequence, not verified calendar dates. On mock days reserve four
hours instead of the normal two. If a mock has already been seen, replace it
with an unseen complete Silver contest from the official archive.

## Normal day: 120 minutes

1. 15 minutes: a due re-solve, starting from a blank file, or finish yesterday's
   re-solve if it needs longer.
2. 25 minutes: read an unlabelled problem; make examples and write brute force.
3. 40 minutes: derive and implement. After 20-30 genuinely stuck minutes, use
   one hint, not the full explanation. Write down what that hint changed.
4. 25 minutes: test/prove/debug, or study the explanation if still blocked.
5. 15 minutes: close all help; reconstruct the derivation and log the attempt.

If a due re-solve takes the whole block, defer the new problem. **Depth wins.**
An editorial-assisted implementation is useful practice, not an independent solve.
Use `--result editorial` after reading an official editorial outside the trainer.

When an attempt exposes a forgotten algorithm, use 15-20 minutes of the
derive/implement or study block to refresh that specific tool with the
corresponding USACO Guide module. Close the reference, explain its invariant
and complexity, and implement a tiny example from memory. Defer new work if
needed rather than adding hours. Keep this targeted: do not reread an entire
algorithm syllabus before starting problems. Treat a solution using reference
help as assisted practice; verify recall with a later unaided re-solve.

| Day | Main assignment | What to do before coding |
| --- | --- | --- |
| 1 | Original drills A/B; Counting Haybales if time | Diagnose algorithm recall and C++ rust; refresh only exposed gaps; distinguish repeated query work from one-time sorting |
| 2 | Subsequences Summing to Sevens | Translate the condition into an equation between two prefix states |
| 3 | Diamond Collector | Solve one group first; explain why two individually best groups may overlap |
| 4 | Convention | Replace optimization with a yes/no question; prove that question is monotone |
| 5 | Moocast; drill C if needed | Name nodes and directed edges before choosing traversal |
| 6 | Why Did the Cow Cross the Road III | Remove forbidden transitions; count cows, not grid cells |
| 7 | **Mock 1: 2020 December Silver** | Four hours, all three problems, no assistance; write actual test results |
| 8 | Mock 1 postmortem; no mandatory new card | Reconstruct one missed model; identify recall vs recognition vs proof vs code failure |
| 9 | Cow Dance Show | Derive what the next event must be; separate simulation from optimization |
| 10 | Rental Service | Fix one global choice; compare all possible split counts |
| 11 | MooTube; Paired Up only if time | Simplify a path condition; prove an exchange instead of guessing greedy |
| 12 | **Mock 2: 2021 January Silver** | Four hours; test whether recognition improved on unseen problems |
| 13 | Mock 2 postmortem; weakest due re-solves | Re-solve one accessible miss and one previously assisted card without help |
| 14 | Light review, 60-90 minutes maximum | Review your own trigger/error notes, toolchain, account, and contest rules |

Mountain View and Closing the Farm are optional extension cards, not extra
mandatory work. Paired Up is optional if Day 11 is already full.
`next` follows the main card sequence, not a calendar; mock/postmortem days
are scheduled here and started explicitly with `mock`.

## If only one hour/day

Keep Haybales, Sevens, Convention, Moocast, Countcross, and one of Diamond
Collector/Rental Service. Preserve re-solves and at least one full mock if
possible. Skip optional cards and broad new topics. A short mock is triage
practice, not evidence of four-hour endurance.

## Blind mock protocol

Start a separate four-hour timer (or the official archive's stated duration).
Read all three problems in the first 10-15 minutes. Choose by the clarity of
your model, not problem order. Write a correct brute force/partial solution
when useful, check the subtask constraints, and keep a working version before
optimizing. After 25-35 minutes with no new model or useful experiment, switch
problems. Reserve the last 20 minutes for overflow, bounds, I/O, and submissions.

Record per problem: independent model found? proof? implementation? official
tests passed/total if available? minutes? first wrong assumption?
Do not report local sample success as a full solve or invent a mock score.
If official scores are available, record them alongside which problems and
subtasks you solved independently. Use that evidence to track Silver problem
solving, not promotion eligibility; there is no universal passing score assumed
by this plan.

## Readiness check, not a guarantee

Are previously rusty tools now usable without references? Can you turn a
model into tested code and explain why your former wrong idea fails?
Track how many problems you solve independently in a fresh mock, with judge
evidence where available, and which subtasks you can solve on the others.
Two independent full solves is a useful practice milestone, not a definition
or guarantee of passing Silver.
If recurring gaps remain, use the next contest as a measured attempt and continue the same
re-solve cycle; do not cram a long list of unfamiliar advanced algorithms.
