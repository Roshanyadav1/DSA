---
title: "Climbing Stairs"
number: 202
slug: 202-climbing-stairs
level: Basic
visualizer: climbing-stairs
related: dsa/15-dynamic-programming/problems/01-climbing-stairs
difficulty: Easy
patterns: [1d-dp, fibonacci]
link: https://leetcode.com/problems/climbing-stairs/
---

> 📖 Full deep-dive with more approaches: [Climbing Stairs](../../../dsa/15-dynamic-programming/problems/01-climbing-stairs/)

## Problem

A staircase has `n` steps. Each move climbs **1 or 2 steps**. Return the number of distinct
ways to reach step `n` from the ground (step 0). Order matters: `1+2` and `2+1` are different.

- **Input:** integer `n` (1 ≤ n ≤ 45)
- **Output:** number of distinct ways

## Example

```text
Input:  n = 3
Output: 3         (1+1+1, 1+2, 2+1)

Input:  n = 5
Output: 8
```

## Approach

Think about the **last move**: to stand on step `i` you came either from step `i-1` (a 1-step)
or from step `i-2` (a 2-step). These two groups don't overlap, so the counts simply add up.
That is exactly the Fibonacci recurrence, shifted by one.

**Brute force:** recursion `ways(n) = ways(n-1) + ways(n-2)`, O(2ⁿ) time.

**DP formulation**
- **State:** `dp[i]` = number of ways to reach step `i`.
- **Transition:** `dp[i] = dp[i-1] + dp[i-2]`.
- **Base case:** `dp[0] = 1` (one way: do nothing), `dp[1] = 1`.
- **Fill order:** `i = 2 … n`.

**Recursion → memo → tabulation**
1. Memoize the recursion with `memo[i]` to cut it to O(n).
2. Tabulate bottom-up from the base cases.
3. Only `dp[i-1]` and `dp[i-2]` are read, so two variables are enough (O(1) space).

## Dry Run

`n = 5`:

| i | dp[i-2] | dp[i-1] | dp[i] |
|---|---------|---------|-------|
| 2 | 1 | 1 | 2 |
| 3 | 1 | 2 | 3 |
| 4 | 2 | 3 | 5 |
| 5 | 3 | 5 | 8 |

Answer: 8.

## Complexity

- **Time:** O(n), one addition per step.
- **Space:** O(n) for the table, O(1) with rolling variables.

## Edge Cases

- `n = 1` → 1 (don't index `dp[2]` when it doesn't exist).
- `n = 2` → 2.
- Big `n` (beyond 45) overflows `int`; use `long long` or a modulo.

## Tips & Tricks

- "Count the ways to reach the end, moves of size 1 or 2" = Fibonacci in disguise.
- Reason about the **last step taken**, not the first; this gives the transition directly.
- `dp[0] = 1` (empty path) is the key base case; many people wrongly set it to 0.
- Generalises: allowed steps `{s1, s2, …}` → `dp[i] = Σ dp[i - s]`.

## Interview Follow-ups

- Min Cost Climbing Stairs: replace `+` with `min` and add the step cost.
- Allowed step sizes given as an array (unbounded "combination sum IV" style counting).
- Some steps are broken: force `dp[broken] = 0`.
- n up to 10¹⁸ with a modulo: matrix exponentiation.
