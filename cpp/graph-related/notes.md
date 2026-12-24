# Graph problems: paper before code

## Resume checkpoint: December 21, 2026

**Problem:** CSES Building Roads, task 1666.
**Code:** `usaco-guide-silver/build_road.cpp`.
**Status:** implementation written with reasoning assistance; not recorded as
an independent solve. Compilation, test results, and judge acceptance have
not been verified in this checkpoint. Time spent was not recorded.

- **My initial insight:** choose one city per connected component and connect
  the representatives with `k - 1` roads.
- **Reasoning developed with help:** DFS discovers a whole component; an
  outer scan finds each new component. Visited marks remain permanent.
- **Recall targets:** explain why returning from recursion does not revisit
  a node, why traversal costs `O(n + m)`, and why `k - 1` roads is minimal.
- **Implementation follow-up:** the current DFS is recursive. Resolve the
  possible call-stack overflow on a 100,000-city chain before calling the
  solution ready for the full constraints.

### Start here tomorrow: December 22

1. **Recall before rereading (10-15 minutes):** on blank paper, reconstruct
   the model, DFS contract, outer scan, minimum-road proof, and complexity.
   Trace a graph with a cycle and an isolated city. Then compare with these
   notes and identify any step that still needed help.
2. **Finish and validate Building Roads:** address recursion depth, compile
   with warnings enabled, and test the sample, one city, no roads, an already
   connected graph, a cycle plus an isolated city, and a 100,000-city chain.
   Check that the added roads connect everything and number exactly `k - 1`;
   a valid answer need not match the sample's exact roads. Submit to CSES
   and record the actual judge result if available.
3. **Log before stopping:** record the result, assistance used, actual minutes
   if measured, remaining confusion, and one concrete next action. An assisted
   completion is progress, but not evidence of an independent solve.
4. **Only then continue:** if DFS mechanics are still shaky, trace or implement
   one tiny traversal from memory. Otherwise return to `docs/plan.md`, using
   `python3 trainer.py review` and `python3 trainer.py next` for catalog work.
   Defer new work if this review uses the available study time.

Building Roads is not in `cards.json`, so the trainer cannot log or schedule it.
Keep its checkpoint here; do not log it under an unrelated card. The trainer
currently reports zero logged attempts, which does not mean no practice happened.
For catalog problems, use the logging command documented in `README.md`.

### End-of-session habit

Before closing the editor, update this checkpoint with:

```text
Date / problem:
Stage and evidence: paper model / code written / local tests / judge result
Help used:
Minutes: measured or estimated; unknown if not recorded
Remaining gap:
Next session's first action:
```

Record only what actually happened. A useful checkpoint makes the next action
clear; it does not need to reconstruct every minute of the session.

## When is the paper solution ready?

Start coding when you are translating decisions, not still inventing the
algorithm. You do not need to write C++ on paper.

Before coding, answer:

1. **What information do I need?** Identify the graph representation and the
   state to track.
2. **What does each operation accomplish?** Give DFS/BFS a clear contract.
3. **What are the exact steps?** Write plain-language pseudocode, including how
   searches start and when they stop.
4. **Why does it work?** Explain correctness and, if required, optimality.
5. **Will it fit the constraints?** Check time, memory, edge cases, and recursion
   depth.

Then hand-trace a small example, tracking the actual state the code will use.
Include a cycle or an isolated node when relevant.

**Stopping rule:** if you can trace the algorithm without saying "somehow" and
explain why it works, start coding. Syntax, variable names, and routine I/O can
wait.

## Example: CSES Building Roads

Problem: https://cses.fi/problemset/task/1666

### Initial insight

Choose one representative city from each connected component. If there are
`k` components, connect consecutive representatives using `k - 1` roads.

The bridge from the insight to an algorithm is:

> How do I discover the components? DFS marks one whole component. An outer
> scan finds every component.

### Draw and trace

```text
1 -- 2 -- 3     4 -- 5     6
```

Use an undirected adjacency list, a `visited` array, and a `representatives`
list.

**DFS contract:** starting from an unvisited city, mark every city reachable
from it as visited.

| City being scanned | Already visited? | Action |
|---|---|---|
| 1 | No | Save representative 1; DFS marks 1, 2, 3 |
| 2, 3 | Yes | Skip |
| 4 | No | Save representative 4; DFS marks 4, 5 |
| 5 | Yes | Skip |
| 6 | No | Save representative 6; DFS marks 6 |

Representatives: `[1, 4, 6]`. Add roads `1--4` and `4--6`.

### Plain-language algorithm

```text
Build an adjacency list, storing each road in both directions.
Initially, all cities are unvisited.

For each city:
    If it is unvisited:
        Save it as a representative.
        Run DFS from it.

Print the number of representatives minus one.
Print a road between each pair of consecutive representatives.
```

### Why it works

- Each DFS visits exactly the component containing its starting city.
- The outer scan starts a search only for an undiscovered component, so it
  saves exactly one representative per component.
- Connecting the representatives in a chain makes all components connected.
- A new road reduces the component count by at most one. Reaching one component
  from `k` requires at least `k - 1` roads; the chain achieves this minimum.

### Constraints and edge cases

- Time: `O(n + m)`; additional space: `O(n + m)`, including the adjacency list.
- Already connected: one representative, zero new roads.
- No roads: every city is a representative, so add `n - 1` roads.
- One city: zero new roads.
- Up to 100,000 cities: a long chain can overflow the C++ call stack with
  recursive DFS. An explicit-stack DFS avoids that risk.

### Deriving the time complexity

My initial confusion: the outer scan is O(n), and DFS can touch O(n) cities,
so why is the total not O(n^2)? With neighbor loops inside DFS, why is it
not O(nm)?

**Count the total work actually performed, not the nesting alone.** Permanent
visited marks prevent a full traversal from repeating for each outer city.

```cpp
for (int u = 1; u <= n; u++) {
    if (!visited[u]) {
        dfs(u);
    }
}
```

- **Outer scan:** checks all n cities once, for O(n) work. An already-visited
  city is skipped in O(1).
- **City visits:** each city is entered by DFS exactly once across all
  searches, for O(n) work apart from its neighbor loop.
- **Neighbor checks:** a call for city u scans only `adj[u]`, not every road.
  Even a neighbor that is already visited costs a check, but each city's
  adjacency list is scanned only once. The total is
  `adj[1].size() + ... + adj[n].size() = 2m` for an undirected graph, since
  each road is stored at both endpoints.

For roads `1--2`, `2--3`, and `2--4`, the neighbor-loop lengths are 1, 3, 1,
and 1. Together they perform 6 checks, equal to twice the 3 roads, not n times
all the roads.

Thus the scan and traversal together cost `O(n + n + 2m) = O(n + m)`.
Building the adjacency list also takes O(n + m), and outputting at most n - 1
new roads takes O(n), so the whole algorithm remains O(n + m).

Another way to see it: a DFS started by the outer scan explores one entire
unvisited component, not just the starting city's direct neighbors. If the
components have sizes `(n1, m1), (n2, m2), ...`, their traversal costs add:

```text
O(n1 + m1) + O(n2 + m2) + ... = O(n + m)
```

The components do not overlap. If the graph is connected, only the first
outer iteration launches DFS; the rest skip. If every city is isolated,
there are n DFS launches, but each does only constant work.

**Takeaway:** multiply nested-loop costs when the inner work really repeats
for every outer iteration. Here, add the sizes of the distinct components
and adjacency lists actually explored. Scanning the entire road list once
per city would instead cost O(nm); revisiting nodes without permanent marks
would lose this once-per-city traversal guarantee.

### C++ warning: signed indices and unsigned sizes

The compiler warned about comparing different signedness in this loop:

```cpp
for (int i = 0; i < reprs.size() - 1; ++i) {
    // Connect reprs[i] and reprs[i + 1].
}
```

`int` is signed and can represent negative values. A vector's `.size()`
returns its unsigned `size_type` (for `vector<int>`, `std::size_t`).
Comparing these types triggers `-Wsign-compare`; this is a warning, not
by itself a compilation error.

There is also a separate risk: if the vector is empty, the unsigned
expression `reprs.size() - 1` wraps to a huge positive value rather than -1.
Building Roads has at least one representative for valid input, but avoiding
this subtraction makes the loop safe for empty vectors too.

Use the size-compatible index type and start at the second element:

```cpp
for (std::size_t i = 1; i < reprs.size(); ++i) {
    cout << reprs[i - 1] << ' ' << reprs[i] << '\n';
}
```

This prints consecutive representative pairs. With zero or one element,
the loop does not execute. Include `<cstddef>` when using `std::size_t`
explicitly.

**Takeaway:** match index types to container sizes, and avoid subtracting
from an unsigned size when the container might be empty.

## DFS traversal versus backtracking

"Depth-first" describes the exploration order, not how many solutions are found.

| Goal | Visited state and stopping behavior |
|---|---|
| Find one path | Stop and return success when a valid path is found. |
| Visit every reachable node | Keep nodes permanently visited; explore all reachable unvisited neighbors. |
| Enumerate all simple paths | Track nodes on the current path; undo those path-specific marks when returning so other paths can use them. |

Building Roads uses **traversal**, not all-path enumeration. Do not reset
`visited` when returning: later searches must skip components already explored.

Recursive DFS still returns to earlier calls and tries other neighbors, but
returning does not mean you must undo visited state.

### Why marking a node does not prevent returning

My confusion: with edges `1--2`, `2--3`, and `2--4`, if DFS marks 1, 2, and 3,
how can it return from 3 to the already-visited 2 and then reach 4?

**A function return is not another traversal into a node.** `visited` controls
whether to make a new recursive call. It does not prevent resuming a call
that is already on the call stack.

```cpp
void dfs(int u) {
    visited[u] = true;
    for (int v : adj[u]) {
        if (!visited[v]) {
            dfs(v);
        }
    }
}
```

Assuming neighbors are explored in the order shown:

```text
dfs(1): mark 1; call dfs(2), pausing dfs(1).
    dfs(2): mark 2; skip visited neighbor 1; call dfs(3).
        dfs(3): mark 3; skip visited neighbor 2; finish.
    Resume the existing dfs(2) call after dfs(3) returns.
    Continue its neighbor loop; 4 is unvisited, so call dfs(4).
        dfs(4): mark 4; skip visited neighbor 2; finish.
    dfs(2) finishes.
dfs(1) resumes and finishes.
```

There is no new `dfs(2)` call when returning from 3. The original `dfs(2)`
remembers its place in its neighbor loop and continues with the next neighbor.

### When to mark and when to undo

- **Connected-component traversal:** mark a node when entering DFS, before
  exploring its neighbors. This prevents cycles and duplicate exploration.
  Leave it marked after returning: it means "already discovered," and the
  outer component scan must also remember that fact.
- **Backtracking over candidate paths:** a mark can instead mean "used in the
  current candidate." Undo that mark after exploring the choice so a different
  candidate can use the node. For example, a cow used in one lineup branch
  must be available in another branch.
- **Copied candidate state:** if each branch receives fresh copies of the
  remaining choices and partial answer, there may be no shared state to undo.
  This still explores alternatives through backtracking.

**Takeaway:** both traversal and backtracking return to earlier calls.
Backtracking restores candidate-specific state when necessary; Building Roads
keeps discovery state permanently. Decide what a mark means before deciding
whether to reset it.

## Connecting Two Barns: December 23, 2026

Problem: https://usaco.org/index.php?page=viewproblem2&cpid=1159
Code: `usaco-guide-silver/connecting_barns_2021dec.cpp`.

### Solution idea and simplification

My initial insight was to find the connected components, then consider both
a direct connection and an indirect connection through another component.
The part I overcomplicated was how to organize all the candidate field pairs.

Let `A` contain field 1 and `B` contain field N. Define
`best_cost(A, B)` as the minimum `(a - b)^2` over fields in those components.

- If `A` and `B` are the same component, the answer is already 0.
- Otherwise, start with the direct cost `best_cost(A, B)`.
- For each other component `C`, compare against
  `best_cost(A, C) + best_cost(C, B)`. The two connections may use different
  fields in `C`, because those fields are already connected.

**Simplification:** fix and sort one component, then iterate over the fields
in the other component. For each field `j`, use `lower_bound` in the sorted
component. Only the element at that position, if it exists, and its
predecessor, if it exists, can be closest to `j`. Keep the smallest squared
difference; there is no need to construct or organize every pair.

Sort the endpoint components `A` and `B` once, and use them as the sorted
side of the searches for every `C`. Pass vectors by const reference to avoid
repeated copies. Together with component discovery, this takes
`O(N + M + N log N)` time and `O(N + M)` space.

### DFS: update at the right level

My mistake was appending the component to the shared `components` collection
inside DFS, after the neighbor loop. That line runs once per recursive call,
not once per whole component.

DFS should collect the reachable fields and mark them visited. In `main`,
start with an empty component, run DFS, and then store or classify the
completed component exactly once:

```cpp
vector<int> component;
find_connected(i, component, adj);
components.push_back(component);
```

This example assumes DFS accepts `component` by reference. Updating visited
marks and collecting nodes inside DFS is appropriate; storing the completed
component belongs after the outer DFS call returns.

### Variable shadowing: global and local are different objects

I accidentally declared local variables with the same names as globals:
`n` and `one`. DFS or `best_cost` used the globals, while `main` read or
checked the locals. Matching names do not make them the same variable.

Prefer passing the needed state explicitly. If using a global, assign or
clear that existing variable rather than redeclaring a local with its name.
For example, `one.clear()` clears the global, whereas
`vector<int> one = {};` inside `main` creates a separate local vector.
Compile with `-Wshadow` to help catch this mistake.

### Overflow happens before assignment

This is not safe when `n` is an `int`:

```cpp
long long cost = (n - 1) * (n - 1);
```

The multiplication uses two `int` operands, so it can overflow before the
result is assigned to `long long`. Promote an operand before multiplying:

```cpp
long long cost = 1LL * (n - 1) * (n - 1);
```

Use `long long` consistently for costs, return values, and the final minimum.
Changing only the destination type, or casting after multiplication, does
not fix overflow during the calculation.

## Redistributing Gifts: December 23, 2026

Problem: https://usaco.org/index.php?page=viewproblem2&cpid=1206
Code: `usaco-guide-silver/redistributing_gifts_2022feb.cpp`.
Result: working solution reported by me after assisted debugging and
optimization; not an independent solve.

### Main bridge: turn a candidate gift into a reachability question

My original slow solution considered complete gift assignments using
backtracking. Assign cows one at a time, trying unused gifts that each cow
likes at least as much as her own. If all cows receive a gift, the current
backtracking path represents a valid reassignment. For every cow, compare
the gift in that completed assignment with `res[cow]` and update it if the
new gift is more preferred. Undo the assignment and used-gift mark when
backtracking to try another choice.

Only a complete assignment proves validity; a partial path might leave
another cow with no acceptable unused gift. Different complete assignments
can improve different entries of `res`, so the final answers need not form
one simultaneous reassignment. Enumerating assignments is factorial in the
worst case, explaining why this approach only worked for small test cases.

The modeling step was moving from **"can I complete an assignment for all
cows?"** to **"can this candidate gift belong to an acceptable exchange
cycle?"** A return path proves feasibility without constructing every
assignment: use that cycle and let all other cows keep their gifts.

My next idea was to check cow `i`'s gifts from most preferred downward
and take the first valid one. The important missing step was translating
"valid" into something I could actually check, even with a slow solution.

Build a directed graph: `u -> v` means cow `u` prefers gift `v` to her own
gift `u`. Stop adding edges when reaching `u` in her wishlist. Keeping her
own gift is always allowed and does not need an explicit self-edge.

For a candidate gift `j`, the edge `i -> j` already exists. The remaining
question is: **can I follow acceptable exchanges from `j` back to `i`?**
This is the DFS target, not merely reaching any dead end or finding any cycle.

```text
i -> j -> k -> i
```

Cow `i` takes gift `j`, cow `j` takes gift `k`, and cow `k` takes gift `i`.
Everyone on the cycle improves; everyone outside it can keep their gift.
Conversely, every reassignment is a permutation and decomposes into cycles,
so giving `i` gift `j` requires such a return path.

The answers are individual possibilities, not a single assignment built
greedily: do not reserve gifts or modify the graph after answering a cow.

**Intermediate graph algorithm (not the original backtracking solution):**
for each cow `i`, try each better gift `j`
in preference order and run DFS from `j` with target `i`. Stop at the first
success; if none works, keep gift `i`. With a fresh visited array for every
candidate, this is `O(N^2 * (N + M))`, or `O(N^4)` for a dense graph.

**Takeaway:** first make the feasibility test precise. "Try preferred gifts"
becomes an algorithm only after defining what makes a candidate achievable.
Then optimize the repeated work.

### Bug: cycles that do not contain the target cow

Without visited marks, searching from `j` can loop forever in a cycle that
does not involve target cow `i`:

```text
Target: 1
2 -> 3 -> 2 -> 3 -> ...
```

Check `j == i` for success, then skip an already-visited node. Otherwise mark
it before exploring its outgoing edges. Do not unmark it when returning:
this is reachability, not enumeration of all possible exchange paths.

### Optimization: reset visited once per cow, not once per gift

All candidate searches for the same cow have the same target `i`. If one
search returns false, every node it explored cannot reach `i`; later
candidates can safely skip those nodes. If a search succeeds, stop checking
gifts for that cow immediately.

```text
For each cow i:
    Clear visited.
    For each gift j preferred over i, in preference order:
        If DFS(j, target=i) succeeds:
            Record j and stop.
    Otherwise keep i.
```

Keep visited marks between candidates for this cow, but reset them before
the next cow because the target changes. This reuse relies on failed
searches fully exploring their reachable unvisited nodes and on stopping
the candidate loop immediately after success.

For example, consider these edges while the target is cow 1:

```text
2 -> 4 -> 5
3 -> 4
```

Trying gift 2 explores nodes 2, 4, and 5 and fails to reach 1. When trying
gift 3 next, reaching visited node 4 does not require exploring it again:
the previous search already established that it cannot reach 1.

During recursion, a visited mark means "already discovered," not
necessarily "finished and proven unable to reach the target." It prevents
cycling while the active calls finish exploring their other neighbors.
After a whole candidate search returns false, all its explored nodes are
known unable to reach the current target.

**The information is target-specific.** A node that cannot reach cow 1
might still reach cow 2. Carrying marks into cow 2's searches would wrongly
skip paths that could now succeed. Keep visited shared across candidates
for one cow; clear it when starting a different cow.

### Time complexity: count repeated work, not just nested loops

Let `M` be the number of directed edges; it can be `O(N^2)`.

| Part | Time |
|---|---|
| Read wishlists and build ranks | `O(N^2)` |
| Build adjacency lists | `O(N^2)` |
| Find the best gift for every cow, sharing visited per cow | `O(N * (N + M))`, at most `O(N^3)` |
| Print answers | `O(N)` |

For one cow, clearing visited costs `O(N)` and scanning candidate gifts
costs at most `O(N)`. Across all those candidate DFS calls together, each
node's adjacency list is scanned at most once because visited stays shared.
The total graph exploration is `O(N + M)` for that cow, not that amount
for every candidate. Already-visited nodes can still receive calls, but
those calls return immediately; neighbor checks are counted in the `M`
edges scanned.

Over all cows, the search costs:

```text
N cows * O(N + M) = O(N * (N + M)) = O(N^3) in a dense graph.
```

If `fill` moves inside the candidate loop, the worst case instead becomes:

```text
N cows * N candidates * O(N + M) per DFS = O(N^4) in a dense graph.
```

The fills themselves contribute only `O(N^3)`: up to `N^2` calls, each
clearing `N` entries. The bigger problem is that clearing the marks lets
each candidate repeat the entire graph exploration. Moving `fill` outside
the candidate loop changes how much DFS work repeats, not just the number
of fills.

Overall, the final solution takes `O(N^3)` worst-case time and `O(N^2)`
space for the graph, wishlists, and ranks.

### Other debugging lessons

- I forgot `++j` in the candidate `while` loop. A failed DFS retried the same
  gift forever, causing termination even on the sample. Make sure every
  non-breaking loop iteration advances.
- Resetting visited for every candidate fixed stale state but repeated too
  much work and led to two judge timeouts. The scope of visited state is
  part of the algorithm, not just a correctness detail.
- Checking `adj[cow].empty()` is redundant: it means her own gift is first,
  so there are already no better candidates to try. It does not fix the
  repeated-search bottleneck.

## Moocast Gold: set access and binary-search indices

Code: `usaco-guide-silver/moocast_2016dec_gold.cpp`.

### Accessing a set element by position

`std::set` stores unique elements in comparator order (ascending by default),
not insertion order. It has no `operator[]` or random-access iterators.
To access a valid 0-based position, advance an iterator:

```cpp
#include <iterator>
#include <set>

std::set<int> values = {25, 100, 400};
int index = 1;
auto it = std::next(values.begin(), index);
int value = *it; // 100
```

Before using this, ensure `0 <= index < values.size()`. Do not dereference
`end()` or advance past it. Reaching position `index` costs `O(index)`
iterator steps; it is not constant-time indexing.

If repeated indexed access is needed, copy the set into a vector once:

```cpp
std::vector<int> powers(flat_dist.begin(), flat_dist.end());
```

Include `<vector>`. This preserves the set's sorted, unique values, costs
`O(K)` time and extra space for `K` elements, and makes `powers[index]`
an `O(1)` operation.

### My mistake: `mid` was an index, not the candidate power

I binary-searched positions in the sorted candidate distances, but passed
`mid` directly to DFS as the power threshold:

```cpp
dfs(cow, mid, dist); // Wrong when mid indexes the candidate list.
```

For candidates `[25, 100, 400]`, `mid == 1` means the candidate power is
`100`, not `1`. The feasibility check compares squared distances with a
candidate power, so it must receive that value:

```cpp
int mid = low + (high - low) / 2;
int x = powers[mid];
dfs(cow, x, dist);
```

Here, `low`, `high`, and `mid` are all indices. Move the bounds based on
whether `powers[mid]` connects all cows, and output `powers[low]` when the
search finishes, not `low`. The candidate list must be nonempty before
indexing it.

**Takeaway:** distinguish searching a value range from searching a candidate
array. If the bounds represent actual powers, `mid` is already a power.
If the bounds represent array positions, translate with `powers[mid]`
before checking feasibility.
