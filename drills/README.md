# Three original bridge drills

These are small diagnostic exercises, not reproduced USACO statements.
Do not inspect `reference/` until after your attempt.
Use stdin/stdout. Each output is one integer.

## How to use these as a returning learner

The goal is rebuilding fluency for Silver, not learning every algorithm from
scratch or preparing for Gold. These drills diagnose different gaps:
remembering a tool, recognizing when to use it, proving it, and coding it.

First try a drill for 15-20 minutes without references. Write a tiny brute force
and identify where you get stuck; an incomplete attempt is useful diagnosis.
Then use the matching refresher below only if needed. Spend 15-20 minutes
repairing that gap, close the material, and implement a small example from
memory before returning to the drill. If the whole session is needed for one
drill, move the others to later days.

The prompts under each drill are coaching, not a blind assessment. After using
them or a reference, count the attempt as assisted practice. Re-solve from a
blank file on a later day; success means you can explain and implement the
method without help, not merely recognize the reference code.

## A: divisible segment (`segment`)

Input: `N M` followed by N nonnegative integers.
`1 <= N <= 200000`, `1 <= M <= 200000`, values <= 10^9.
Output the maximum length of a contiguous nonempty segment whose sum is
divisible by M, or zero if no such segment exists.

```
Input:
5 5
2 3 1 4 2
Output:
4
```

First write O(N^2) enumeration for tiny inputs. What two states determine a
segment's sum? Which part of a state matters for divisibility? Why retain the
earliest occurrence? Try `N=1`, a zero, M=1, and a valid segment starting at index 0.

## B: ordered batches (`batches`)

Input: `N B C` followed by N nonnegative arrival times.
`1 <= N <= 200000`, `1 <= B,C <= N`, `B*C >= N`, times <= 10^9.
Partition the arrivals into at most B batches of at most C items each. A
batch's cost is its latest arrival minus its earliest arrival. Minimize the
maximum batch cost. Output that cost. Input arrivals need not be sorted.

```
Input:
5 2 3
1 2 8 9 10
Output:
2
```

For small N, enumerate cuts in sorted order; justify why crossing assignments
are unnecessary. Then fix a candidate cost and ask whether it is achievable.
Prove both the checker and monotonicity. Try identical arrivals, C=1, one
batch, and a capacity boundary that forces a new batch.

## C: relay stations (`relay`)

Input: N, followed by N lines `x y r`.
`1 <= N <= 200`, `-100000 <= x,y <= 100000`, `0 <= r <= 100000`.
Station i may send directly to j if their Euclidean distance is at most r_i.
Messages can be relayed. Output the greatest number of stations reachable
from any one station, including itself.

```
Input:
3
0 0 2
2 0 2
4 0 0
Output:
3
```

Draw directed edges before coding. Can a station reached by two paths be
counted twice? Does a new source need fresh visited state? Try a cycle,
one-way reachability, equality at the radius boundary, and isolated stations.

## Feedback

### Targeted refreshers: read after an attempt

| Drill | If the mechanics are forgotten | Recall check with the reference closed |
| --- | --- | --- |
| A | Review prefix sums, half-open ranges, and modular arithmetic in the [prefix sums module](https://usaco.guide/silver/prefix-sums) | Compute prefixes for three values; derive a segment sum; explain the empty prefix and why the earliest matching state matters |
| B | Review sorting and [binary search on an answer](https://usaco.guide/silver/binary-search); practice the feasibility checker separately | Hand-simulate batches for a fixed bound; explain both constraints; write a first-feasible search and test a zero answer |
| C | Review adjacency lists and [graph traversal](https://usaco.guide/silver/graph-traversal) | Traverse a tiny directed cycle; mark each station once; reset visited for a new source; check squared-distance arithmetic |

Write a solution in `work/` and use `trainer.py check` with your own input and
expected-output files. The repository tests compare the **reference** programs
against independent tiny brute-force models; passing those tests does not
test your file. Adapt the same ideas to test your implementation.
Afterwards open the matching reference and reconstruct its invariant.
Record whether the main gap was recall, recognition, proof, or implementation.
Use that diagnosis to choose your next refresher, not to restart a full syllabus.
