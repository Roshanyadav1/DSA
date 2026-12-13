---
title: Dynamic Programming
slug: dynamic-programming
order: 9
summary: "Turn exponential recursions into polynomial solutions by defining a state, a transition, base cases and a fill order: 1D, knapsack, string, interval and grid DP."
---

## Overview

Dynamic programming applies when a problem has **overlapping subproblems** (the same
sub-question is asked many times) and **optimal substructure** (the best answer is built from
best answers to smaller questions). Every problem in this section is solved the same way:

1. Write the **recursion** (brute force) with a clear meaning for its parameters.
2. Add a cache → **memoization** (top-down).
3. Flip it into a loop → **tabulation** (bottom-up), choosing a fill order where every
   dependency is already computed.
4. If only the last row/few cells are read, **compress the space**.

Key patterns:
- **1D DP / Fibonacci family:** Fibonacci, Climbing Stairs, Jump Game, Word Break.
- **Knapsack (0/1 and unbounded):** take-or-skip over items vs. reuse allowed; subset sum, partition, counting subsets, coin change, rod cutting.
- **Subsequence DP:** LIS ("ending at i"), MSIS, LCS / Edit Distance (two-string grid).
- **Interval / partition DP:** `dp[i][j]` over a range with a split point: MCM, palindromic subsequence, palindrome partitioning.
- **Grid DP:** paths and costs moving right/down, largest square.
- **DP with extra state:** last choice (Ninja Training), eggs × floors (min-max).

## Problems

| # | Problem | Level | Difficulty | Pattern | Animated |
|---|---------|-------|------------|---------|----------|
| 201 | [Fibonacci (DP approach)](./201-fibonacci/) | Basic | Easy | 1d-dp | |
| 202 | [Climbing Stairs](./202-climbing-stairs/) | Basic | Easy | 1d-dp | ▶ |
| 203 | [Coin Change Problem](./203-coin-change-problem/) | Basic | Medium | unbounded-knapsack | ▶ |
| 204 | [Minimum Coins for Target](./204-minimum-coins-for-target/) | Basic | Medium | unbounded-knapsack | ▶ |
| 205 | [0/1 Knapsack Problem](./205-0-1-knapsack-problem/) | Basic | Medium | knapsack | ▶ |
| 206 | [Subset Sum Problem](./206-subset-sum-problem/) | Basic | Medium | knapsack | |
| 207 | [Partition Equal Subset Sum](./207-partition-equal-subset-sum/) | Basic | Medium | knapsack | |
| 208 | [Count Subsets with Given Sum](./208-count-subsets-with-given-sum/) | Basic | Medium | knapsack | |
| 209 | [Longest Common Subsequence](./209-longest-common-subsequence/) | Intermediate | Medium | 2d-dp | ▶ |
| 210 | [Longest Increasing Subsequence](./210-longest-increasing-subsequence/) | Intermediate | Medium | 1d-dp | ▶ |
| 211 | [Longest Palindromic Subsequence](./211-longest-palindromic-subsequence/) | Intermediate | Medium | interval-dp | |
| 212 | [Edit Distance](./212-edit-distance/) | Intermediate | Medium | 2d-dp | ▶ |
| 213 | [Matrix Chain Multiplication](./213-matrix-chain-multiplication/) | Intermediate | Hard | interval-dp | |
| 214 | [Egg Dropping Puzzle](./214-egg-dropping-puzzle/) | Intermediate | Hard | minimax-dp | |
| 215 | [Palindrome Partitioning](./215-palindrome-partitioning/) | Intermediate | Hard | partition-dp | |
| 216 | [Rod Cutting Problem](./216-rod-cutting-problem/) | Intermediate | Medium | unbounded-knapsack | |
| 217 | [Maximum Product Cutting](./217-maximum-product-cutting/) | Intermediate | Medium | 1d-dp | |
| 218 | [Jump Game](./218-jump-game/) | Advanced | Medium | 1d-dp | |
| 219 | [Minimum Jumps to Reach End](./219-minimum-jumps-to-reach-end/) | Advanced | Medium | 1d-dp | |
| 220 | [Maximum Sum Increasing Subsequence](./220-maximum-sum-increasing-subsequence/) | Advanced | Medium | lis | |
| 221 | [Largest Square in Matrix (DP on Grid)](./221-largest-square-in-matrix/) | Advanced | Medium | grid-dp | |
| 222 | [Unique Paths (Grid DP)](./222-unique-paths/) | Advanced | Medium | grid-dp | ▶ |
| 223 | [Minimum Path Sum (Grid DP)](./223-minimum-path-sum/) | Advanced | Medium | grid-dp | |
| 224 | [Ninja Training Problem](./224-ninja-training-problem/) | Advanced | Medium | 2d-dp | |
| 225 | [Word Break Problem (DP)](./225-word-break-problem/) | Advanced | Medium | 1d-dp | |

## Study Order & Tips

Suggested order (each group reuses the previous one's ideas):

1. **Warm-up 1D:** 201 → 202 → 218 → 219 (recursion → memo → table → O(1) space).
2. **Knapsack family:** 205 → 206 → 207 → 208 → 203 → 204 → 216 → 217.
3. **Subsequences:** 210 → 220 → 209 → 212 → 211.
4. **Grid DP:** 222 → 223 → 221.
5. **Extra state / strings:** 224 → 225 → 215.
6. **Interval & min-max (hardest):** 213 → 214.

Tips:
- Before coding, write four lines: **state** (what `dp[...]` means in words), **transition**,
  **base case**, **fill order**. If you can't say the state in one sentence, it's wrong.
- Always start from the recursion; memoization is then mechanical, and tabulation is just
  the same recursion evaluated in dependency order.
- Think about the **last decision** (last coin, last word, last step, last multiplication):
  it almost always gives the transition.
- Knapsack loop direction: 0/1 → capacity **descending**; unbounded → **ascending**.
  For counting, coins outer = combinations, amount outer = permutations.
- Interval DP must be filled by **length** (or `i` descending), never plain `i` ascending.
- Seed counting/boolean DPs with `dp[0] = 1 / true` (the empty choice), and min-DPs with a safe INF
  (`target + 1`, `1e9`), never `INT_MAX + 1`.
- The answer isn't always `dp[n]`: for "ending at i" states (LIS, MSIS, largest square) it is `max(dp)`.
- Compress space only after the 2D version is correct; check which cells you overwrite.
