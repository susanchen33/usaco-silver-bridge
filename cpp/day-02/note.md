# Day 2: Subsequences Summing to Sevens

- **Restatement:** Find the longest consecutive group whose sum is divisible by 7. Preserve the original input order; output 0 if no valid group exists.

- **Tiny example:** Initially skipped because I recognized the method from drill A. Cases to work through: `[7]` has answer 1, `[1]` has answer 0, and `[1, 6, 7]` has answer 3. The last case checks a group starting at the first element and repeated remainder-zero prefixes.

- **Brute force:** Define `P[i]` as the sum of the first `i` elements, with `P[0] = 0`. Enumerate all prefix-index pairs `0 <= i < j <= N` and check whether `P[j] - P[i]` is divisible by 7. With precomputed prefix sums, each check is O(1), so the total time is O(N^2). Re-summing every group instead would take O(N^3).

- **Repeated work:** For a fixed endpoint `j`, brute force checks many earlier prefixes with the same remainder. Only the earliest matching index `i0` matters: any later matching index `i` gives `j - i <= j - i0`. Retain the earliest index for each remainder rather than checking every pair.

- **Key claim:** The group between prefix indices `i` and `j` has sum `P[j] - P[i]` and length `j - i`. Its sum is divisible by 7 exactly when `P[j] % 7 == P[i] % 7`. For each endpoint, the earliest matching prefix gives the longest valid group. This is the same structure as drill A, with the modulus fixed at 7.

- **Invariant:** After processing prefix index `i`, each stored index is the earliest occurrence of its remainder, and the current answer is the longest valid group ending at or before `i`. Initialize remainder 0 at prefix index 0, mark other remainders unseen, and initialize the answer to 0. For each new prefix, record its index only if its remainder is unseen; otherwise compare its distance from the earliest matching index with the answer. Never overwrite an earlier occurrence. At termination, every possible endpoint has been considered.

- **Complexity and implementation:** O(N) time and O(1) auxiliary space if I keep only a running remainder and seven earliest indices. Storing a full prefix array instead uses O(N) space. Full prefix sums can reach `50000 * 1000000 = 50000000000`, so they require `long long`; keeping only the running remainder avoids storing that large sum. Prefix indices range from 0 through N. The empty prefix is essential for groups starting at the first element.

- **Tests:** No test results recorded yet. Planned cases: `[7] -> 1`, `[1] -> 0`, `[1, 6, 7] -> 3`, `[0, 0] -> 2`, and `[1, 7] -> 1`. These cover minimum input, no valid group, the whole sequence being valid, zeros, repeated remainders, and a group ending at the last element. Also compare tiny random inputs against brute force. Record actual local results and official judge results separately; knowing the model is not implementation verification.

- **Help used:** Recognized the model independently from drill A. The AI discussion subsequently supplied explanation, indexing and initialization guidance, suggested tests, and a transfer example. No official editorial or trainer hint reported.

- **Mistakes:** No implementation mistakes found yet; testing is not recorded. Initially skipped tiny examples and testing because the method was familiar. Any later bug should be documented with its failing input and violated assumption or invariant.

- **Transfer question:** If the task changes from finding the longest valid group to counting all valid groups, earliest indices alone are insufficient. Every earlier prefix with the same remainder contributes a distinct valid group, so I would need the count of matching prefixes rather than just the earliest index.
