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

## Worked derivation: swaps become connectivity (Wormhole Sort)

[Wormhole Sort](https://usaco.org/index.php?page=viewproblem2&cpid=992)
looks like a simulation: find a path for a misplaced cow, move it home, then
repair the other cows displaced along the way. The important translation is
that we only need to decide **whether sorting is possible**, not construct
the swaps.

- **Vertices are locations**, not cows. Cows move; wormhole endpoints stay fixed.
- **Edges are wormholes.** An edge allows the cows at its endpoints to swap.
- **A path allows rearrangement**, not just one cow's movement. Correctly placed
  cows may move again; only the final arrangement must be sorted.

For example, list the cows at locations 1, 2, 3 as `[3, 2, 1]`, with edges
`1--2` and `2--3`. Swapping locations `(2,3)`, then `(1,2)`, then `(2,3)` gives:

```text
[3, 2, 1] -> [3, 1, 2] -> [1, 3, 2] -> [1, 2, 3]
```

Cow 2 starts correctly placed, moves away, and returns. Do not treat a correctly
placed cow as locked.

**Why connectivity is enough:** along any path, swap from the first edge to
the last, then back along all edges except the last. This exchanges the two
endpoint cows while restoring every interior cow. Thus any two locations in
a connected component can exchange cows, so the component can be rearranged
into any order. Cows cannot leave their component.

The simulation question therefore becomes: **does every cow's starting
location belong to the same connected component as its target location?**
This condition is both necessary and sufficient. No swap simulation or
permanent fixing of individual cows is needed.

Now guess a minimum allowed width W. Keep only edges with width >= W,
label the connected components with DFS/BFS, and check that condition for
every cow. Keep the original weighted adjacency list; skip edges with
width < W during traversal rather than rebuilding the list. Reset component
labels for each check.

- If W is invalid, lower it to allow more edges.
- If W is valid, try a higher value to discard narrower edges.

Increasing W can only remove edges and split components, never create new
connections. Feasibility therefore changes from true to false: binary search
for the **largest valid W**. Each check costs O(N + M), for total
O((N + M) log(max width)) time and O(N + M) space. If the cows are already
sorted, output -1 instead.

**Recognition cue:** when a problem allows repeated swaps along fixed links
and asks only whether a final arrangement is achievable, first ask which
objects must remain inside each connected component. If links are also
restricted by a guessed threshold, combine connectivity with a monotone
feasibility check.

### Mistakes from this attempt

These record the original reasoning gaps and implementation bugs, even after
the code is corrected.

| Mistake or uncertainty | Correction to remember |
| --- | --- |
| Trying to route and permanently fix each cow, worrying that later swaps undo progress | Only the final arrangement matters. Correct cows may move again; reason about reachability instead of simulating a sorting sequence. |
| Knowing the topic is connected components but not seeing the translation | Locations are vertices, legal swaps are edges, and each component permits any rearrangement of its cows. Check whether each cow and its destination stay in the same component. |
| Thinking each threshold requires rebuilding the adjacency list, or that DFS/BFS no longer uses one | Build the weighted adjacency list once. During each traversal, follow only edges with width >= W. |
| Trying to search for a set of location IDs inside the component vector | Store a label per location: `component[i]` is its component ID. Compare `component[i] == component[cows[i]]` for every i. |
| Passing `components` by value to DFS | Use `vector<int>& components`: all calls must update the same labels. Copies lose the updates and add substantial time and memory costs. |
| Using `visited.resize(n + 1, false)` to reset a check | `resize` preserves existing elements. Use `visited.assign(n + 1, false)` before every threshold check; reset component labels and the group counter too. |
| Using the lower midpoint with `low = mid` when seeking the largest valid W | Use `mid = low + (high - low + 1) / 2`. Otherwise, when `high == low + 1` and `low` is valid, the loop never advances. |
| Printing -1 when the final connectivity check fails | -1 means the input is already sorted. Detect that separately. Otherwise sorting is guaranteed possible, the minimum edge width is valid, and binary search ends at the answer. |

For the component vector, distinguish the **index** (a location) from the
**value** (a group label). For example, `component[2] == component[5]` means
locations 2 and 5 are connected; neither label needs to equal 2 or 5.

Tiny regression cases for the original bugs:

- Two cows `[2, 1]`, one edge `1--2` of width 5: answer 5, not -1.
  The original pass-by-value DFS left the caller's labels unchanged.
- Already sorted `[1, 2]`, one edge of width 5: answer -1, not 5.
- Search bounds 5 and 6, with 5 valid: the next iteration must shrink the
  interval. The original lower-midpoint update could loop forever.
- Run two connectivity checks on the same graph: each must visit vertices
  afresh, even when `visited` already has the desired size.

Additional implementation cautions, not observed wrong-answer causes:
`valid` only reads labels, so accept `const vector<int>&` to avoid a copy.
A chain can make recursive DFS reach depth N (up to 100000 here); iterative
DFS/BFS avoids relying on the call-stack limit.
