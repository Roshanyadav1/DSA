---
title: 0/1 Knapsack
slug: zero-one-knapsack
difficulty: Medium
order: 5
patterns: [dynamic-programming, knapsack, 2d-dp, take-or-skip]
companies: [Amazon, Flipkart, Microsoft, Morgan Stanley, Meta]
leetcode: https://www.geeksforgeeks.org/problems/0-1-knapsack-problem0945/1
visualizer: knapsack-01
---

## Problem

You have `n` items; item `i` has weight `wt[i]` and value `val[i]`. Your bag holds at most
`W` total weight. Each item can be taken **at most once** (whole — you can't take a fraction:
that's what "0/1" means). Return the **maximum total value** you can carry.

(GFG problem; the LeetCode family includes Partition Equal Subset Sum, Target Sum, Ones and Zeroes.)

## Examples

```text
Input:  wt = [1, 3, 4], val = [15, 20, 30], W = 4
Output: 35
Explanation: Take items 0 and 1 → weight 1 + 3 = 4, value 15 + 20 = 35.
             Item 2 alone (weight 4) gives only 30.
```

```text
Input:  wt = [4, 5, 1], val = [1, 2, 3], W = 4
Output: 3
Explanation: Item 2 (weight 1, value 3). Item 0 also fits but adding both exceeds W.
```

```text
Input:  wt = [4, 5, 6], val = [1, 2, 3], W = 3
Output: 0
Explanation: Nothing fits.
```

## Constraints

- `1 <= n <= 1000`
- `1 <= W <= 1000`
- `1 <= wt[i], val[i] <= 1000`

## Intuition

For each item there are exactly two choices: **take it** (if it fits) or **skip it**. After
deciding item `i`, the rest of the problem only depends on *which items remain* and *how much
capacity remains* — so the state is `(i, w)`.

Greedy by value/weight ratio works for the *fractional* knapsack but **not** 0/1: with
`W = 4`, `wt = [3, 2, 2]`, `val = [5, 3, 3]`, greedy by ratio takes item 0 (ratio 1.67) and
gets 5, but items 1 + 2 give 6.

| Step | Answer |
|---|---|
| State | `dp[i][w]` = max value using only the first `i` items with capacity `w` |
| Transition | `dp[i][w] = max(dp[i-1][w], val[i-1] + dp[i-1][w - wt[i-1]])` (second term only if `wt[i-1] <= w`) |
| Base case | `dp[0][w] = 0` (no items), `dp[i][0] = 0` (no capacity) |
| Order | `i = 1..n`, any `w` order (row `i` reads only row `i-1`) |
| Answer | `dp[n][W]` |

## Approach 1: Brute Force

**Recursion** over the items, take or skip:

```cpp
int best(int i, int w) {                   // items i..n-1 still to decide, capacity w
    if (i == n || w == 0) return 0;
    int skip = best(i + 1, w);
    int take = (wt[i] <= w) ? val[i] + best(i + 1, w - wt[i]) : 0;
    return max(skip, take);
}
```

That enumerates all `2^n` subsets → `O(2^n)` time, `O(n)` stack. Many different subsets leave
the same `(i, w)` pair (e.g. taking item 0 or item 1 when both weigh 2) → overlap.

## Approach 2: Optimal

### 2a. Memoization

1. `memo[n][W+1]` filled with `-1`.
2. `best(i, w)`: base case as above; return cached if present.
3. Compute `max(skip, take)`, store, return.
4. `n·(W+1)` states, O(1) each → `O(n·W)`.

### 2b. Tabulation (2D)

1. `dp[n+1][W+1]` all zeros.
2. For `i = 1..n`, for `w = 0..W`:
   - `dp[i][w] = dp[i-1][w]` (skip)
   - if `wt[i-1] <= w`: `dp[i][w] = max(dp[i][w], val[i-1] + dp[i-1][w - wt[i-1]])` (take)
3. Return `dp[n][W]`.

### 2c. Space-optimised (1D, reverse loop)

1. `dp[W+1]` zeros. It represents "row `i-1`" before processing item `i`.
2. For each item, loop `w = W down to wt[i]`: `dp[w] = max(dp[w], val[i] + dp[w - wt[i]])`.
3. **Why downward?** `dp[w - wt[i]]` (a smaller index) hasn't been updated for this item yet,
   so it still holds the previous row's value → the item is used at most once. Going upward
   would let `dp[w - wt[i]]` already include item `i`, allowing reuse (= unbounded knapsack).

## Dry Run

`wt = [1, 3, 4]`, `val = [15, 20, 30]`, `W = 4`. Rows = items considered, columns = capacity.

| i (item) | w=0 | w=1 | w=2 | w=3 | w=4 |
|---|---|---|---|---|---|
| 0 (none) | 0 | 0 | 0 | 0 | 0 |
| 1 (wt 1, val 15) | 0 | 15 | 15 | 15 | 15 |
| 2 (wt 3, val 20) | 0 | 15 | 15 | 20 | 35 |
| 3 (wt 4, val 30) | 0 | 15 | 15 | 20 | **35** |

Interesting cells:

| Cell | skip = dp[i-1][w] | take = val + dp[i-1][w - wt] | result |
|---|---|---|---|
| dp[1][1] | 0 | 15 + dp[0][0] = 15 | 15 |
| dp[2][3] | 15 | 20 + dp[1][0] = 20 | 20 |
| dp[2][4] | 15 | 20 + dp[1][1] = 35 | 35 |
| dp[3][4] | 35 | 30 + dp[2][0] = 30 | **35** |

1D version, same data (dp shown after each item, `w` loops 4 → wt):

| after item | dp[0..4] |
|---|---|
| start | [0, 0, 0, 0, 0] |
| item 0 (wt 1) | [0, 15, 15, 15, 15] |
| item 1 (wt 3) | [0, 15, 15, 20, 35] |
| item 2 (wt 4) | [0, 15, 15, 20, 35] |

## Complexity

| Version | Time | Space |
|---|---|---|
| Recursion | O(2ⁿ) | O(n) |
| Memoization | O(n·W) | O(n·W) + O(n) stack |
| Tabulation 2D | O(n·W) | O(n·W) |
| 1D reverse loop | O(n·W) | O(W) |

This is **pseudo-polynomial**: polynomial in the *value* `W`, not in the number of bits of `W`.
Knapsack is NP-hard in general; DP is efficient only when `W` is small.

## Edge Cases

- Nothing fits → 0.
- `W = 0` → 0.
- An item heavier than `W` is just never taken (`wt <= w` check).
- Very large `W` (1e9) but small `n` with small values → swap roles: `dp[value] = min weight`.

## Follow-ups & Interview Tips

- **Subset Sum / Partition Equal Subset Sum:** boolean knapsack, `dp[s] |= dp[s - x]`, reverse loop.
- **Target Sum:** reduces to counting subsets with sum `(total + target) / 2`.
- **Unbounded knapsack:** same 1D code but loop `w` **upward**.
- **Which items?** Keep the 2D table: if `dp[i][w] != dp[i-1][w]`, item `i-1` was taken → `w -= wt[i-1]`.
- **Fractional knapsack:** greedy by `val/wt` is optimal there — a great contrast question.
- Say "take or skip, state = (item index, remaining capacity)" in the first minute.

## Related Problems

- [Partition Equal Subset Sum](https://leetcode.com/problems/partition-equal-subset-sum/)
- [Target Sum](https://leetcode.com/problems/target-sum/)
- [Ones and Zeroes](https://leetcode.com/problems/ones-and-zeroes/)
- [Last Stone Weight II](https://leetcode.com/problems/last-stone-weight-ii/)
- [Coin Change (unbounded)](../03-coin-change/)
