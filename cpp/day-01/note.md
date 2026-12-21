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

## Follow-up practice: recursive backtracking and exhaustive search

My initial recursive backtracking approach to drill B was a reasonable
brute-force starting point, even though it was too slow for the full constraints.
Recursive backtracking explores a choice, returns, and tries another choice;
recursion alone does not imply backtracking. I want to practice defining
state, choices, transitions, and stopping conditions before coding.

Practice these past USACO problems in order, in separate focused blocks:

- [ ] [Back and Forth - December 2018 Bronze](https://usaco.org/index.php?page=viewproblem2&cpid=857):
  practice a short sequence of choices, changing state, and counting distinct
  outcomes. This is the closest match to the recursion practice I want.
- [ ] [Livestock Lineup - December 2019 Bronze](https://usaco.org/index.php?page=viewproblem2&cpid=965):
  practice building an ordering one choice at a time, avoiding reuse, and
  checking constraints. Use recursive enumeration for this exercise, even
  though other approaches are possible.
- [ ] [Bovine Genomics - US Open 2017 Silver](https://usaco.org/index.php?page=viewproblem2&cpid=739):
  practice enumerating combinations without duplicates. Three nested loops
  suffice; use this to distinguish exhaustive search from problems that
  benefit from recursion rather than forcing recursion everywhere.

Before coding each problem, answer:

1. What information completely describes the current situation?
2. What choices are legal next?
3. What changes after a choice, and what must be restored before trying another?
4. When is an outcome complete, and can different choice sequences produce
   the same outcome?

For a recursive solution, write: "Every recursive call represents ___;
choosing ___ creates a smaller remaining task because ___." Explain why the
initial call is valid and why each transition preserves that meaning.
Arguments passed by value have their own copies; explicitly undo changes
when mutating shared state.

Start Back and Forth with a 30-45-minute block. Draw a miniature version with
two buckets per barn and trace two branches before handling the full input.
Try defining the state and transitions before reading an editorial. Record
help used, actual test results, and any failing assumptions after each attempt.
These are planned exercises, not completed solves.

## Back and Forth: branch state and pass-by-value

- **Mistake:** Used `milk_b1 -= bkt` or `milk_b1 += bkt` inside the choice loop before calling the recursive function. This changes the current call's milk amount, so later bucket choices start from an already-modified state. Each iteration represents an alternative choice, not another consecutive transfer.
- **Pass-by-value does not restore the caller:** The recursive call receives a copy of the value passed to it. It cannot change the caller's milk variable, and returning does not undo changes made by the caller before the call.
- **Subtraction versus assignment:** `milk_b1 - bkt` computes a new value without changing `milk_b1`. `milk_b1 -= bkt` changes `milk_b1`, even if written directly inside the recursive call's argument list. Nothing automatically knows how to undo an expression.
- **Tiny trace:** With milk 1000 and alternative buckets 1 and 2, passing `milk_b1 - bkt` sends 999 to the first branch and 998 to the second; the caller stays at 1000. Repeatedly doing `milk_b1 -= bkt` instead sends 999 and then 997.
- **Why the vectors worked:** `auto next_b1 = bkt_b1;` and `auto next_b2 = bkt_b2;` create fresh copies inside each loop iteration. Erasing and appending modify only those copies, leaving the current call's vectors unchanged for the next choice. Milk needs the same independence.
- **Fix:** Pass `milk_b1 - bkt` when moving a bucket out of barn 1, and `milk_b1 + bkt` when moving one back. Alternatively, create a fresh `next_milk` inside each iteration and modify it. If modifying `milk_b1` itself, explicitly undo the change after the recursive call and before trying the next choice.
- **Help used:** AI explained the difference between computing an argument and modifying the caller's state. No corrected-code test results were recorded in this discussion.

## Livestock Lineup: ordered search and recursive return values

- **Search state:** Each call represents a partial lineup and the remaining unused cows. Choosing one remaining cow fills the next position and leaves one fewer position to fill. Trying every remaining cow in every call enumerates all `8! = 40,320` complete permutations; checking the constraints selects the valid ones.
- **Ordering:** Start the remaining cows in alphabetical order and try them in that order at every position. Erasing a chosen cow from a copy preserves the order of the others. Depth-first search then visits complete lineups in lexicographic order, so the first valid lineup is the smallest. This is ordered exhaustive search, not greedy selection: an unsuccessful choice must still be abandoned so the next choice can be tried.
- **Collecting versus stopping:** My current approach appends every valid lineup to a global `vector<vector<string>>` and outputs the first. That is correct with ordered traversal, but stores and searches more than necessary. Assigning `results = ans` to a single result vector instead would overwrite earlier answers unless the search stops after the first success.
- **Global output with `void`:** A recursive function returning nothing can legitimately communicate through a global result container. `void` means no return value, not no effect. An output parameter passed by reference is another option that makes the output dependency explicit. Neither approach automatically stops the search.
- **Return only exits one call:** Returning from a successful leaf resumes its parent immediately after the recursive call. To stop the whole search, every ancestor must detect success and return without trying more choices. With a global result vector, check whether it is nonempty after each recursive call and return if so.
- **Choosing a return type:** Use `void` when the work is recording, printing, or accumulating results through side effects. Return `bool` when the caller needs to know whether a solution was found; the actual lineup can be saved through an output reference. Return a path when the caller needs the solution itself. Counting solutions naturally returns a count. Choose according to what each caller needs from its child.
- **Returning the valid path:** For this problem, a `vector<string>` return value can hold the first valid complete lineup, with an empty vector explicitly meaning that this branch has no solution. This convention is unambiguous because every valid answer has eight cows; for a problem where an empty path could be valid, use a separate success flag or `std::optional` instead.

An alternative to my global result container (not a change to my solution file):

```cpp
vector<string> find_first(vector<string> cows, vector<string> ans) {
    if (cows.empty()) {
        if (valid(ans)) return ans;
        return {};
    }

    for (int i = 0; i < cows.size(); i++) {
        auto next_cows = cows;
        next_cows.erase(next_cows.begin() + i);
        auto next_ans = ans;
        next_ans.push_back(cows[i]);

        auto result = find_first(next_cows, next_ans);
        if (!result.empty()) return result;
    }
    return {};
}
```

Sort the initial cows and call `auto answer = find_first(cows, {});`. An empty
child result means try the next cow; a nonempty result is returned immediately
through every ancestor to the initial caller. The search stops because each
caller explicitly propagates success, not because recursion automatically
stops when a leaf returns.

- **Help used and testing:** AI explained lexicographic traversal, overwriting versus collecting results, adjacency validation by position difference, and success propagation. I reported the collect-all-then-select-first approach solved the problem; no specific judge or local test results were recorded here. The return-value alternative above is explanatory and has not been tested as my solution.

## Bovine Genomics: combinations and early rejection

- **Restatement:** Count triples of distinct genome positions whose three-letter patterns never overlap between spotty and plain cows. Compare the whole pattern at the same three positions, not individual letters or the entire genome.
- **Search state and invariant:** The recursive state is the list of selected positions. Keep its indices strictly increasing. Once three positions are selected, validate them, increment the count if valid, and return regardless of validity.
- **Mistake - permutations instead of combinations:** Without increasing indices, `(0, 1, 2)` and `(1, 2, 0)` were counted separately even though they select the same positions. Each unordered triple has six permutations. Restricting the search to `a < b < c` generates each triple exactly once without a deduplication container.
- **Search improvement:** Previously scanned every index from `0` to `M - 1` at each recursive level. Now start at `0` for an empty selection, otherwise at `pos.back() + 1`. This avoids reconsidering earlier positions and preserves increasing order by construction. Three nested loops with increasing bounds are an equally valid alternative.
- **Pattern construction:** Build a pattern with `pattern += gene[p]` for each selected position `p`. Appending `gene` instead would use the entire genome and ignore the selected positions.
- **Validation improvement:** Previously built both spotty and plain pattern sets, then checked their intersection. Now build only the spotty pattern set and scan plain cows one at a time. If a plain pattern exists in the spotty set, immediately return `false`: that one overlap already disproves the triple. Return `true` only after every plain cow passes.
- **Avoiding copies:** The validation function takes `pos`, `spot`, and `unspot` by `const` reference, avoiding copies of both genome collections for every candidate triple while preventing modification.
- **Complexity:** There are `M choose 3` candidate triples. Each pattern has three letters and only `4^3 = 64` distinct patterns are possible. With `std::set`, each check uses O(N log(K + 1)) time and O(K) pattern storage, where K <= min(N, 64); thus overall time is O(M^3 N) for this fixed alphabet and pattern length. Early rejection saves work on invalid triples but does not change the worst-case bound. Encoding patterns into a 64-entry boolean array was discussed but is not used in my current solution.
- **Testing:** I reported that the optimized solution passed all tests. No individual test cases, timings, or judge details were recorded in this discussion.
- **Help used:** AI clarified the disjoint-pattern interpretation, identified duplicate position orderings and the base-case issue, and suggested increasing-index enumeration, reference parameters, and single-set validation with early rejection.
- **Takeaway:** Decide whether order matters before enumerating choices. Enforce uniqueness in the search structure, avoid copying large read-only inputs, and stop validation as soon as one counterexample settles the result.