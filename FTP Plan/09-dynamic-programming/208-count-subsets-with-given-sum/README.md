---
title: "Count Subsets with Given Sum"
number: 208
slug: 208-count-subsets-with-given-sum
level: Basic
difficulty: Medium
patterns: [knapsack, counting-dp, take-or-skip]
link: https://www.geeksforgeeks.org/problems/perfect-sum-problem5633/1
---

## Problem

Given an array of non-negative integers `arr[]` and a `target`, count the subsets whose elements
sum to `target`. Subsets are chosen by **index**, so equal values at different positions give
different subsets. Return the count modulo `1e9 + 7`.

- **Input:** `arr[]`, `target`
- **Output:** number of subsets (mod 1e9+7)

## Example

```text
Input:  arr = [1, 2, 3, 3], target = 6
Output: 3         ({1,2,3₁}, {1,2,3₂}, {3₁,3₂})

Input:  arr = [0, 1], target = 1
Output: 2         ({1}, {0,1})
```

## Approach

Same take/skip structure as Subset Sum (#206), but instead of asking "is it possible?" we add
up the number of ways from both choices. Skipping and taking an element produce disjoint sets
of subsets, so `ways = ways(skip) + ways(take)`.

**Brute force:** enumerate all 2ⁿ subsets and check each sum, O(2ⁿ · n).

**DP formulation**
- **State:** `dp[i][s]` = number of subsets of the first `i` elements with sum `s`.
- **Transition:** `dp[i][s] = dp[i-1][s] + (arr[i-1] ≤ s ? dp[i-1][s - arr[i-1]] : 0)`.
- **Base case:** `dp[0][0] = 1` (empty subset), `dp[0][s>0] = 0`.
  Do **not** force `dp[i][0] = 1` for all i: zeros can double the count of sum 0.
- **Fill order:** `i = 1 … n`, `s = 0 … target`.

**Recursion → memo → tabulation → 1D**
1. Memo `f(i, s)` = skip + take, base `f(n, s) = (s == 0)`.
2. Tabulate the 2D table from `dp[0][0] = 1`.
3. 1D row: `dp[s] += dp[s - x]` with `s` **descending, down to x inclusive** (includes `s = 0`
   when `x = 0`, which correctly doubles `dp[0]`).

## Dry Run

`arr = [1, 2, 3, 3], target = 6`, 1D row `dp[0..6]`:

| after | 0 | 1 | 2 | 3 | 4 | 5 | 6 |
|-------|---|---|---|---|---|---|---|
| start | 1 | 0 | 0 | 0 | 0 | 0 | 0 |
| 1 | 1 | 1 | 0 | 0 | 0 | 0 | 0 |
| 2 | 1 | 1 | 1 | 1 | 0 | 0 | 0 |
| 3 | 1 | 1 | 1 | 2 | 1 | 1 | 1 |
| 3 | 1 | 1 | 1 | 3 | 2 | 2 | 3 |

Answer `dp[6] = 3`.

## Complexity

- **Time:** O(n · target).
- **Space:** O(target) for the 1D row (O(n · target) for memo / 2D).

## Edge Cases

- Zeros: each zero doubles every count (take it or not). Handled by `dp[0][0] = 1` only.
- `target = 0` → count includes the empty subset (and 2^k with k zeros).
- Large counts → apply the modulo after every addition.

## Tips & Tricks

- "How many subsets / ways … each element once" → counting 0/1 knapsack (`||` → `+`).
- Target Sum (+/− signs) reduces to this with `target = (total + T) / 2`.
- The zero-element trap is the #1 wrong answer on GFG; test `[0, 0, 1]`.
- Descending inner loop for 0/1, ascending would be unbounded (Coin Change #203).

## Interview Follow-ups

- Count partitions with a given difference `d`: count subsets with sum `(total + d) / 2`.
- Target Sum (LeetCode 494).
- Count with unlimited reuse → Coin Change II (#203).
- Return the subsets themselves → backtracking.
