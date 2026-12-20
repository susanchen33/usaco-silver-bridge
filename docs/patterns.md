# Read after an attempt: claims that justify tools

This is a repair reference, not a menu to consult before blind practice.
Use the corresponding USACO Guide module for a forgotten implementation.

## Reactivate a rusty tool

After an attempt, select only the row related to the gap you found. Before
returning to the problem, close your references and check that you can:

1. Describe the tool's input, output, and conditions for correctness.
2. Trace it on a tiny example, including an empty or boundary case.
3. Implement its core operation from a blank file.
4. State its invariant and time/space cost.

If one step fails, refresh that step rather than studying unrelated algorithms.
This rebuilds previously learned Silver tools; the table is not a syllabus to
memorize or a reason to move on to Gold topics.

| Observation | Legal transformation | Proof obligation | False friend |
| --- | --- | --- | --- |
| Many sums over fixed contiguous ranges | Store prefix sums; subtract two states | Prefix indices match the chosen half-open range | Range minima cannot be recovered by subtracting prefix minima |
| A range sum must be divisible by m | Compare prefix remainders | Difference divisible by m iff remainders equal | Forgetting the empty prefix loses ranges starting at the first item |
| Fixed positions, many interval counts | Sort; subtract lower/upper bound indices | Sorted interval corresponds to one contiguous index range | `lower_bound(R)` excludes values equal to R |
| Sorted window has bounded max-minus-min | Move a nondecreasing right endpoint | Removing the left item cannot invalidate the old right endpoint | Arbitrary sums with negative values need not have monotone windows |
| Minimize a worst-case value | Binary search a feasibility predicate | Predicate is monotone AND checker is correct | A monotone but incorrect greedy checker still yields a wrong answer |
| Movement/relaying through allowed transitions | Build a graph, traverse from a state | Reachability corresponds exactly to valid paths | Geometric proximity may produce directed, not undirected, edges |
| Need number of unreachable pairs | Label components, combine their populations | No allowed edge joins distinct components | Grid component size is not necessarily its number of cows |
| Repeatedly need the next event | Min-heap of finish times | Heap contains exactly currently scheduled finishes | Sorting durations changes a required input order |
| Two competing uses of the same objects | Fix a split count; optimize each side | Exchange puts the strongest contributors on the correct side | Locally larger immediate revenue can waste future store capacity |
| A geometric shape contains another | Transform to interval endpoints, sort and sweep | Tie order processes potential containers first | Sorting only by height discards horizontal position |

## Worked derivation: fixed interval queries

Start by scanning all N positions for each query: O(NQ). The scan only tests
whether L <= x <= R; it does not depend on the original order. Sort once.
Now all qualifying positions occupy a consecutive slice. Its start is the
first position >= L; its end is the first position > R. Their index difference
is the count. This gives O(N log N + Q log N), including preprocessing.
The insight is **changing representation so the query becomes two boundaries**,
not simply "the problem uses binary search."

## Worked derivation: a bound on the worst wait

For a guessed bound W, sorted arrivals placed on the same bus must fit both
a capacity limit and a last-minus-first arrival limit. From the first unassigned
arrival, fill the longest legal prefix. Any legal first bus can consume at most
that prefix; taking fewer leaves at least as much work. If a feasible solution
uses a shorter first prefix, move the extra early arrivals onto this bus and
remove them from later buses; those buses remain feasible. Repeat the exchange.
The greedy checker therefore minimizes bus count. Increasing W never invalidates
an assignment, so feasibility changes from false to true. **These are two
separate proofs**: checker correctness and predicate monotonicity.

## Worked derivation: directed relay

A direct transmission is one directed edge. A sequence of relays is a path.
Counting only immediate neighbours misses paths of length two or more.
One traversal counts everything a chosen source can reach; repeated sources
are justified if N is small enough. Reset visited per source, but mark it as
soon as enqueued/pushed to avoid duplication and cycles.
Squared distances preserve the comparison and avoid floating-point rounding.
