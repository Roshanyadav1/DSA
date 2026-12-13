---
title: "0/1 Knapsack Problem"
number: 205
slug: 205-0-1-knapsack-problem
level: Basic
visualizer: knapsack-01
related: dsa/15-dynamic-programming/problems/05-zero-one-knapsack
difficulty: Medium
patterns: [knapsack, 2d-dp, take-or-skip]
link: https://www.geeksforgeeks.org/problems/0-1-knapsack-problem0945/1
---

> 📖 Full deep-dive with more approaches: [0/1 Knapsack](../../../dsa/15-dynamic-programming/problems/05-zero-one-knapsack/)

## Problem

There are `n` items; item `i` has weight `wt[i]` and value `val[i]`. A bag holds at most `W`
weight. Each item can be taken **at most once** and cannot be split. Return the maximum total
value that fits.

- **Input:** `wt[]`, `val[]`, capacity `W`
- **Output:** maximum value

## Example

```text
Input:  wt = [1, 3, 4, 5], val = [1, 4, 5, 7], W = 7
Output: 9        (take the items of weight 3 and 4: value 4 + 5)
```

## Approach

Greedy by value/weight ratio fails because items can't be split. Instead, for each item make
the only two choices possible: **skip it** or **take it** (if it fits). The best answer for
"first i items, capacity w" depends only on smaller item prefixes, so it is a DP over
(item index, remaining capacity).

**Brute force:** take/skip recursion over all 2ⁿ subsets, O(2ⁿ).

**DP formulation**
- **State:** `dp[i][w]` = best value using the first `i` items with capacity `w`.
- **Transition:** `dp[i][w] = max(dp[i-1][w], val[i-1] + dp[i-1][w - wt[i-1]])` (second term only if `wt[i-1] ≤ w`).
- **Base case:** `dp[0][w] = 0` (no items), `dp[i][0] = 0` (no capacity).
- **Fill order:** `i = 1 … n`, and for each row `w = 0 … W`.

**Recursion → memo → tabulation → 1D**
1. Memo: `f(i, w)` cached in an `n × (W+1)` table.
2. Tabulation: fill the 2D table row by row.
3. 1D: one array `dp[w]`, looping `w` **downwards** so `dp[w - wt]` still holds the
   previous row's value (each item used at most once).

## Dry Run

`wt = [1,3,4,5], val = [1,4,5,7], W = 7` (rows = items used so far):

| items \ w | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 |
|-----------|---|---|---|---|---|---|---|---|
| none | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| +(1,1) | 0 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| +(3,4) | 0 | 1 | 1 | 4 | 5 | 5 | 5 | 5 |
| +(4,5) | 0 | 1 | 1 | 4 | 5 | 6 | 6 | 9 |
| +(5,7) | 0 | 1 | 1 | 4 | 5 | 7 | 8 | 9 |

Answer `dp[4][7] = 9`.

## Complexity

- **Time:** O(n · W), one cell per (item, capacity).
- **Space:** O(n · W) for 2D, O(W) for the 1D version.

## Edge Cases

- `W = 0` or no items → 0.
- An item heavier than `W` can only be skipped.
- Pseudo-polynomial: huge `W` (10⁹) needs a different DP (e.g. over value instead of weight).

## Tips & Tricks

- "Pick a subset, each at most once, under a capacity, maximise something" → 0/1 knapsack.
- Take/skip recursion is the template for subset sum, partition, target sum (#206–208).
- 1D version: **reverse** capacity loop for 0/1, forward loop for unbounded. Mixing them up is the classic bug.
- Off-by-one: with `dp[i][w]` meaning "first i items", the current item is `i-1`.

## Interview Follow-ups

- Print which items were chosen: walk back from `dp[n][W]` comparing with `dp[i-1][w]`.
- Unbounded knapsack (rod cutting #216): forward loop.
- Fractional knapsack: greedy by ratio, O(n log n).
- Huge W but small total value: `dp[v]` = min weight to reach value v.
