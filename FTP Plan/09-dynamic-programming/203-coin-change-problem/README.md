---
title: "Coin Change Problem"
number: 203
slug: 203-coin-change-problem
level: Basic
visualizer: coin-change
related: dsa/15-dynamic-programming/problems/03-coin-change
difficulty: Medium
patterns: [unbounded-knapsack, 1d-dp, counting-dp]
link: https://leetcode.com/problems/coin-change-ii/
---

> 📖 Full deep-dive with more approaches: [Coin Change](../../../dsa/15-dynamic-programming/problems/03-coin-change/)

## Problem

Given coin denominations `coins[]` (unlimited supply of each) and a target `amount`, return the
**number of combinations** that make up `amount`. Order does not matter (`1+2` and `2+1` are the
same combination). (The "fewest coins" variant is #204.)

- **Input:** `coins[]`, `amount`
- **Output:** number of combinations (0 if none)

## Example

```text
Input:  amount = 5, coins = [1, 2, 5]
Output: 4        (5 | 2+2+1 | 2+1+1+1 | 1+1+1+1+1)

Input:  amount = 3, coins = [2]
Output: 0
```

## Approach

Each combination is fully described by *how many* of each coin it uses. If we decide the
coins one denomination at a time, each multiset is counted exactly once, so no permutation
duplicates. For each coin we either **skip it forever** or **use it once more and stay on it**
(unbounded supply).

**Brute force:** recursion over (index, remaining) trying take/skip, exponential time.

**DP formulation**
- **State:** `dp[i][a]` = ways to make amount `a` using coins `0..i-1`.
- **Transition:** `dp[i][a] = dp[i-1][a] (skip coin i-1) + dp[i][a - c] (use it again, if a ≥ c)`.
- **Base case:** `dp[i][0] = 1` (empty combination); `dp[0][a>0] = 0`.
- **Fill order:** coins outer, amount inner from small to large.

**Recursion → memo → tabulation → 1D**
1. Memo: `f(i, a)` with a `(n+1) × (amount+1)` cache.
2. Tabulation: fill rows coin by coin.
3. 1D: `dp[a] += dp[a - c]`, looping `a` **upwards** (upwards lets the same coin be reused).
   Coins in the outer loop = combinations; amount in the outer loop would count permutations.

## Dry Run

`amount = 5, coins = [1, 2, 5]`, 1D array `dp[0..5]`:

| after coin | dp[0] | dp[1] | dp[2] | dp[3] | dp[4] | dp[5] |
|------------|-------|-------|-------|-------|-------|-------|
| start | 1 | 0 | 0 | 0 | 0 | 0 |
| 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| 2 | 1 | 1 | 2 | 2 | 3 | 3 |
| 5 | 1 | 1 | 2 | 2 | 3 | 4 |

Answer `dp[5] = 4`.

## Complexity

- **Time:** O(n · amount), each (coin, amount) pair is processed once.
- **Space:** O(amount) for the 1D version (O(n · amount) for 2D/memo).

## Edge Cases

- `amount = 0` → 1 (the empty combination).
- No coin can form the amount → 0.
- Large counts can overflow `int`; use `long long` (LeetCode guarantees 32-bit fits).

## Tips & Tricks

- "Unlimited supply" + "count ways" = unbounded knapsack counting.
- Loop order decides the meaning: **coins outer → combinations**, **amount outer → permutations**.
- Unbounded = inner loop ascending; 0/1 = inner loop descending. Remember this pair.
- Base case `dp[0] = 1`, not 0; otherwise every count stays 0.

## Interview Follow-ups

- Fewest coins to make the amount (#204, `min` instead of `+`).
- Count ordered sequences instead (Combination Sum IV): swap the loops.
- Each coin usable at most once → 0/1 knapsack counting (loop amount downwards).
- Print all combinations → backtracking.
