# Day 01 — Drill A

- Initial approach: prefix sums plus all endpoint pairs, O(N²).
- Constraint check: about 20 billion segments; too slow.
- Help used: learned remainder grouping.
- Key shift: instead of examining every start/end index pair, group prefix indices by remainder. For each end index, only the earliest previous index in the matching group matters; all other candidate starts can be skipped.
- Final complexity: O(N log(K+1)) time and O(N+K) space, where K = min(N+1, M). The prefix array stores N+1 values; std::map stores at most K remainders and has logarithmic lookups/inserts. Simpler upper bounds: O(N log N) time and O(N) space.
- Testing: passed 54 brute-force comparisons and 6 boundary/large cases.
- Why it works: a segment [j, i) has sum prefix_sum[i] - prefix_sum[j], which is divisible by M exactly when the two prefix sums have the same remainder modulo M. For each current index i, the earliest previous index with that remainder gives the longest valid segment ending at i. Keep that first occurrence unchanged and update the global maximum across all indices. Initialize remainder 0 at prefix index 0 to represent the empty prefix and include segments starting at the first element.
- Next: re-solve tomorrow without code or notes.

# Day 02 - Drill B
Started Day 1 with only recursive backtraking and extend to Day 2 for optimization and learning

- Initial approach: thought about recursive backtracking but had problems implementing it. Initially tried a state with an unassigned-arrivals vector, then used (i, b, w): arrivals assigned, batches used, and maximum batch cost so far. In the inspected code, the confirmed crash came from a local arrival vector shadowing the empty global vector used by solve. After fixing that, a missing return in the int-valued function caused undefined behavior.
- Constraint check: O(C^B), too slow.
- Help used: redefine the state as (i, b, w)
- Key shift: change the question from "which partition is best" to "Can any partition meet a chosen cost limit W?"
- Final complexity: O(N log N + N log(D+1)) time and O(N) space, where D is the latest arrival time minus the earliest. Sorting costs O(N log N); each feasibility check is O(N), and binary search needs at most about 30 checks for D <= 10^9. When D=0, the search needs no checks.
- Implementation issue 1 - batch size off by one: started add at 1 and incremented after accepting an arrival, so add became one past the accepted count. Advancing i by add skipped an unaccepted arrival. Fix: start add at 0, test arrival[i+add] with add < C and i+add < N, then advance i by the number actually accepted. Regression: arrivals [0, 10], B=1, C=2, W=0 must be infeasible; the minimum answer is 10, not 0.
- Implementation issue 2 - extra batch: while (b <= B && i <= N) allowed another batch after B batches were already used. Fix: while (b < B && i < N), then return i == N. Consuming all arrivals in exactly B batches is valid; remaining arrivals after B batches means failure.
- Binary search recall gap: hesitated between low < high and low <= high. My current first-feasible search keeps the answer inside the inclusive interval [low, high], with high feasible. A feasible mid remains a candidate, so high = mid; an infeasible mid is excluded, so low = mid + 1. Use low < high: when low == high, that single candidate is the answer. Using low <= high with these same updates would loop forever at a feasible singleton because high = mid changes nothing. A low <= high version is also valid, but needs different updates, such as high = mid - 1 with the feasible answer saved separately; do not mix the two patterns.
- Testing: work/drill_B.cpp passed 33 exhaustive tiny-assignment comparisons and 8 regression/boundary/large cases, including maximum N. Compiled with strict warnings; all large cases completed within the 3-second test timeout.
- Next: reimplement the feasibility checker and first-feasible binary search without notes. Check a zero answer, low == high initially, two remaining candidates, exactly B batches, and a capacity boundary.