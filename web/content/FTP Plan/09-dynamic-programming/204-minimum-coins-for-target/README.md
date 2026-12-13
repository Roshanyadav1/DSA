---
title: "Minimum Coins for Target"
number: 204
slug: 204-minimum-coins-for-target
level: Basic
visualizer: coin-change
related: dsa/15-dynamic-programming/problems/03-coin-change
difficulty: Medium
patterns: [unbounded-knapsack, 1d-dp]
link: https://leetcode.com/problems/coin-change/
---

> 📖 Full deep-dive with more approaches: [Coin Change](../../../dsa/15-dynamic-programming/problems/03-coin-change/)

## Problem

Given coin denominations `coins[]` (unlimited supply) and a `target`, return the **fewest coins**
whose values sum exactly to `target`, or `-1` if it cannot be formed.

- **Input:** `coins[]`, `target`
- **Output:** minimum number of coins, or `-1`

## Example

```text
Input:  coins = [1, 2, 5], target = 11
Output: 3        (5 + 5 + 1)

Input:  coins = [2], target = 3
Output: -1
```

## Approach

Greedy ("always take the biggest coin") fails, e.g. coins `[1, 3, 4]`, target 6: greedy gives
`4+1+1` (3 coins) but `3+3` uses 2. So try **every coin as the last coin**: if the last coin is
`c`, the rest is an optimal solution for `target - c`.

**Brute force:** recursion `f(t) = 1 + min over c of f(t - c)`, exponential time.

**DP formulation**
- **State:** `dp[t]` = fewest coins to make amount `t`.
- **Transition:** `dp[t] = min over coins c ≤ t of dp[t - c] + 1`.
- **Base case:** `dp[0] = 0`; everything else starts at "infinity" (`target + 1` works as INF).
- **Fill order:** `t = 1 … target` (smaller amounts first).

**Recursion → memo → tabulation**
1. Memo: cache `f(t)` in `memo[t]`; mark unreachable results as INF.
2. Tabulation: fill `dp[1..target]` left to right.
3. Answer is `dp[target]` if it is still `< INF`, else `-1`.

## Dry Run

`coins = [1, 2, 5], target = 11`:

| t | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 |
|---|---|---|---|---|---|---|---|---|---|---|----|----|
| dp[t] | 0 | 1 | 1 | 2 | 2 | 1 | 2 | 2 | 3 | 3 | 2 | 3 |

E.g. `dp[11] = min(dp[10], dp[9], dp[6]) + 1 = min(2, 3, 2) + 1 = 3`.

## Complexity

- **Time:** O(target · n), each amount tries every coin.
- **Space:** O(target) for the table.

## Edge Cases

- `target = 0` → 0 coins.
- Unreachable target → `-1` (don't return INF).
- Using `INT_MAX` as INF then adding 1 overflows; use `target + 1` instead.

## Tips & Tricks

- "Fewest items, unlimited reuse, exact sum" = unbounded knapsack with `min`.
- Show a greedy counterexample (`[1,3,4]`, 6) to justify DP in an interview.
- INF = `target + 1` is safe because no answer can exceed `target` coins (all coins ≥ 1).
- Loop order (coins vs amount outer) does not matter for `min`, unlike counting (#203).

## Interview Follow-ups

- Count the number of combinations instead (#203).
- Reconstruct which coins were used: store the coin that gave each `dp[t]`.
- Each coin usable once → 0/1 knapsack with `min`.
- Perfect Squares (LeetCode 279): coins are 1, 4, 9, 16, ….
