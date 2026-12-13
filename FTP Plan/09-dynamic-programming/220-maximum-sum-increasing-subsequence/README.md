---
title: "Maximum Sum Increasing Subsequence"
number: 220
slug: 220-maximum-sum-increasing-subsequence
level: Advanced
difficulty: Medium
patterns: [1d-dp, lis]
link: https://www.geeksforgeeks.org/problems/maximum-sum-increasing-subsequence4749/1
---

## Problem

Given an array of positive integers `arr[]`, find the **maximum sum** of a strictly increasing
subsequence (elements in original order, not necessarily adjacent).

- **Input:** `arr[]`
- **Output:** the maximum sum

## Example

```text
Input:  arr = [1, 101, 2, 3, 100, 4, 5]
Output: 106      (1 + 2 + 3 + 100)

Input:  arr = [10, 5, 4, 3]
Output: 10       (just [10])
```

## Approach

This is LIS (#210) where each element is worth its **value** instead of 1. The longest
increasing subsequence isn't necessarily the heaviest (`[1, 2, 3, 4, 5]` has sum 15, while
`[1, 2, 3, 100]` has 106), so we track sums directly. For each `i`, extend the best
increasing subsequence ending at a smaller earlier element.

**Brute force:** take/skip recursion with the previous taken index, O(2ⁿ).

**DP formulation**
- **State:** `dp[i]` = max sum of an increasing subsequence **ending at** index `i`.
- **Transition:** `dp[i] = arr[i] + max(dp[j])` over `j < i` with `arr[j] < arr[i]` (0 if none).
- **Base case:** `dp[i] = arr[i]` (the element alone).
- **Fill order:** `i = 0 … n-1`, inner `j = 0 … i-1`. Answer `max(dp)`.

**Recursion → memo → tabulation**
1. Memo `f(i, prev)` = best sum from index `i` given the last taken index `prev` (take/skip).
2. Tabulate the "ending at i" array above, O(n²).
3. To print the subsequence, keep `parent[i]` and walk back from the best index.

## Dry Run

`arr = [1, 101, 2, 3, 100, 4, 5]`:

| i | arr[i] | best earlier smaller dp[j] | dp[i] |
|---|--------|----------------------------|-------|
| 0 | 1 | — | 1 |
| 1 | 101 | 1 | 102 |
| 2 | 2 | 1 | 3 |
| 3 | 3 | 3 | 6 |
| 4 | 100 | 6 | **106** |
| 5 | 4 | 6 | 10 |
| 6 | 5 | 10 | 15 |

Answer `max(dp) = 106`.

## Complexity

- **Time:** O(n²) (O(n log n) possible with a Fenwick tree / segment tree over compressed values for prefix max).
- **Space:** O(n).

## Edge Cases

- Strictly decreasing array → max element.
- Equal elements can't both be used (strictly increasing).
- Single element → that element.
- With negative numbers the "element alone" base case still works; just don't start `dp` at 0.

## Tips & Tricks

- "Increasing subsequence + maximise sum / weight" → LIS template with `+arr[i]` instead of `+1`.
- The answer is `max(dp)`, not `dp[n-1]`: the best subsequence may end anywhere.
- The O(n log n) `tails` trick from LIS does **not** carry over directly (sums aren't monotone).
- Related shapes: Longest Bitonic Subsequence, Maximum Sum Bitonic Subsequence.

## Interview Follow-ups

- Print the subsequence (parent pointers, see `solution.cpp`).
- Maximum sum bitonic subsequence: MSIS from left + MSIS (decreasing) from right − arr[i].
- n = 10⁵: Fenwick tree for prefix max over value-compressed indices, O(n log n).
