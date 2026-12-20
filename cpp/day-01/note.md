# Day 01 — Drill A

- Initial approach: prefix sums plus all endpoint pairs, O(N²).
- Constraint check: about 20 billion segments; too slow.
- Help used: learned remainder grouping.
- Key shift: instead of examining every start/end index pair, group prefix indices by remainder. For each end index, only the earliest previous index in the matching group matters; all other candidate starts can be skipped.
- Final complexity: O(N log(K+1)) time and O(N+K) space, where K = min(N+1, M). The prefix array stores N+1 values; std::map stores at most K remainders and has logarithmic lookups/inserts. Simpler upper bounds: O(N log N) time and O(N) space.
- Testing: passed 54 brute-force comparisons and 6 boundary/large cases.
- Why it works: a segment [j, i) has sum prefix_sum[i] - prefix_sum[j], which is divisible by M exactly when the two prefix sums have the same remainder modulo M. For each current index i, the earliest previous index with that remainder gives the longest valid segment ending at i. Keep that first occurrence unchanged and update the global maximum across all indices. Initialize remainder 0 at prefix index 0 to represent the empty prefix and include segments starting at the first element.
- Next: re-solve tomorrow without code or notes.