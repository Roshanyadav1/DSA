---
title: Dynamic Programming – Interview Questions
type: interview
---

## Conceptual Questions

### Q1. What two properties must a problem have for DP to apply?

**Optimal substructure** — the optimal answer can be built from optimal answers of smaller
subproblems — and **overlapping subproblems** — the same subproblems recur many times. Merge
sort has optimal substructure but no overlap (each half is unique), so it is divide & conquer,
not DP. Fibonacci has both, so DP gives a huge speed-up.

### Q2. What is the difference between memoization and tabulation?

Memoization is **top-down**: write the recursion and cache results in a map/array. Tabulation is
**bottom-up**: fill a table iteratively from base cases. Memoization only visits reachable states
and is easier to derive; tabulation avoids recursion overhead and stack overflow and makes space
optimisation easy. Both have the same asymptotic time.

### Q3. How do you compute the time complexity of a DP solution?

`#states × work per state`. LCS has `n·m` states and O(1) work each → `O(n·m)`. LIS (O(n²)
version) has `n` states and O(n) work each → `O(n²)`. Interval DP has `n²` states and O(n) split
choices → `O(n³)`.

### Q4. How do you choose the DP state?

List the parameters that change between recursive calls of the brute force. The state must
contain **everything the future depends on** and nothing more. E.g. in 0/1 knapsack the future
depends on "which item am I at" and "how much capacity remains" → `dp[i][w]`.

### Q5. Why does 0/1 knapsack iterate capacity downward in the 1D version, but coin change iterates upward?

In 1D, `dp[w - wt]` is read from the same array. Going **downward**, `dp[w - wt]` still holds the
value from the *previous item's row*, so the current item is counted at most once. Going
**upward**, `dp[w - wt]` may already include the current item, which allows reuse — exactly what
unbounded knapsack (coin change) needs.

### Q6. When does greedy fail where DP succeeds?

When a locally best choice can block a better global answer. Coin change with coins `[1, 3, 4]`
and amount 6: greedy takes 4 → 1 → 1 (3 coins); DP finds 3 + 3 (2 coins). Greedy only works when
an exchange argument proves the local choice is always safe (e.g. canonical coin systems like
`[1, 5, 10, 25]`).

### Q7. How do you reconstruct the actual solution, not just the value?

Keep the full table (don't space-optimise), then **backtrack** from the answer cell: at each cell,
check which transition produced its value and move to that predecessor. For LCS, if
`a[i-1]==b[j-1]` take the char and go diagonal; else go to the larger of up/left. Alternatively
store a `parent` array during the fill.

### Q8. What is a rolling array?

If row `i` only depends on row `i-1`, keep just two rows (or one row with careful loop
direction). This reduces `O(n·m)` space to `O(m)`. Used in LCS, edit distance, grid paths and
knapsack.

### Q9. What is interval DP and how do you order the loops?

States are ranges `dp[l][r]`, and transitions split the range at some `k`. Since `dp[l][r]`
depends on shorter ranges, the outer loop must be the **length** of the interval, then `l`, then
`k`. Examples: matrix chain multiplication, burst balloons, palindrome partitioning.

### Q10. How does DP on trees work?

Do a post-order DFS. Each node returns a small summary (often a pair, e.g. `{best if taken, best
if not taken}`) computed from its children's summaries. The tree structure gives the order for
free — children are always computed before parents — and each node is visited once → `O(n)`.

### Q11. How would you handle very large counts in a DP?

Use `long long` and, if the problem asks, take every addition modulo `1e9+7`. Be careful with
subtraction under modulo: `(a - b + MOD) % MOD`.

### Q12. Memoization causes stack overflow for n = 10^5. What do you do?

Convert to tabulation (iterative), or increase the stack size (not allowed in most judges).
Tabulation is the robust fix and also usually faster due to cache locality.

## Coding Questions Asked Frequently

| Problem | Companies | Key idea |
|---|---|---|
| Climbing Stairs | Amazon, Adobe, Apple | Fibonacci recurrence, O(1) space |
| House Robber / II / III | Amazon, Google, Microsoft | Take or skip; circular → two passes; tree → pair DP |
| Coin Change / II | Amazon, Google, Goldman Sachs | Unbounded knapsack; min vs count |
| Longest Common Subsequence | Google, Amazon, Microsoft | 2D table over prefixes |
| Edit Distance | Google, Amazon, Bloomberg | LCS table with insert/delete/replace |
| Longest Increasing Subsequence | Google, Microsoft, Amazon | O(n log n) tails + binary search |
| 0/1 Knapsack / Partition Equal Subset Sum | Amazon, Flipkart, Meta | Reverse loop over capacity |
| Word Break | Amazon, Meta, Google | `dp[i]` prefix breakable, set lookup |
| Unique Paths / Minimum Path Sum | Amazon, Google, Meta | Grid DP, one-row optimisation |
| Burst Balloons | Google, Amazon | Interval DP, last balloon to burst |

## How to Talk Through It

1. **Say why it's DP.** "There are choices at each step and the same sub-question repeats — e.g.
   `rob(i)` is asked from both `rob(i+1)` and `rob(i+2)` — so I'll use DP."
2. **State the four pieces out loud** before writing code: state in plain English, transition,
   base case, fill order. Write them as comments at the top of your function.
3. **Start with recursion + memo** — it's quick to write correctly. Then offer: "I can convert
   this to bottom-up to avoid recursion, and then reduce space to O(n) / O(1)."
4. **Dry-run a tiny table** (3–5 cells) on the example. Interviewers love seeing a filled table.
5. **Give complexity as states × transition cost**, then mention space before/after optimisation.
6. **Mention edge cases:** empty input, impossible target (return -1), overflow, n = 1.
7. If stuck, say the brute force recursion first — the DP is almost always that recursion plus a cache.
