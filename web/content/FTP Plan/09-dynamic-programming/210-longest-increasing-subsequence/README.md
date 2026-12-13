---
title: "Longest Increasing Subsequence"
number: 210
slug: 210-longest-increasing-subsequence
level: Intermediate
visualizer: lis
related: dsa/15-dynamic-programming/problems/06-longest-increasing-subsequence
difficulty: Medium
patterns: [1d-dp, binary-search, patience-sorting]
link: https://leetcode.com/problems/longest-increasing-subsequence/
---

> 📖 Full deep-dive with more approaches: [Longest Increasing Subsequence](../../../dsa/15-dynamic-programming/problems/06-longest-increasing-subsequence/)

## Problem

Given an integer array `nums`, return the length of the longest **strictly increasing
subsequence** (elements in original order, not necessarily adjacent).

- **Input:** `nums[]`
- **Output:** length of the LIS

## Example

```text
Input:  nums = [10, 9, 2, 5, 3, 7, 101, 18]
Output: 4        (2, 3, 7, 18  or  2, 5, 7, 101)

Input:  nums = [7, 7, 7, 7]
Output: 1
```

## Approach

Ask "what is the longest increasing subsequence that **ends at index i**?" It must come from
some earlier `j` with a smaller value, extended by `nums[i]`. The overall answer is the best
over all end positions.

**Brute force:** take/skip recursion tracking the previous taken index, O(2ⁿ).

**DP formulation (O(n²))**
- **State:** `dp[i]` = length of the LIS ending exactly at index `i`.
- **Transition:** `dp[i] = 1 + max(dp[j])` over `j < i` with `nums[j] < nums[i]` (or 1 if none).
- **Base case:** `dp[i] = 1` (the element alone).
- **Fill order:** `i = 0 … n-1`, inner `j = 0 … i-1`. Answer `max(dp)`.

**Recursion → memo → tabulation → O(n log n)**
1. Memo: `f(i, prev)` take/skip, O(n²) states.
2. Tabulation: the `dp[i]` "ending at i" table above.
3. Optimal: keep `tails[k]` = smallest tail of any increasing subsequence of length k+1.
   For each `x`, `lower_bound` it in `tails` and replace (or append). `tails.size()` is the answer.

## Dry Run

`nums = [10, 9, 2, 5, 3, 7, 101, 18]`:

| i | nums[i] | dp[i] | tails after x |
|---|---------|-------|---------------|
| 0 | 10 | 1 | [10] |
| 1 | 9 | 1 | [9] |
| 2 | 2 | 1 | [2] |
| 3 | 5 | 2 | [2, 5] |
| 4 | 3 | 2 | [2, 3] |
| 5 | 7 | 3 | [2, 3, 7] |
| 6 | 101 | 4 | [2, 3, 7, 101] |
| 7 | 18 | 4 | [2, 3, 7, 18] |

Answer 4.

## Complexity

- **Time:** O(n²) for the DP table; O(n log n) with `tails` + binary search.
- **Space:** O(n) for either.

## Edge Cases

- All equal → 1 (strictly increasing: use `lower_bound`, not `upper_bound`).
- Strictly decreasing → 1.
- Single element → 1.

## Tips & Tricks

- "Longest increasing / chain / nested" in a sequence → LIS "ending at i".
- `tails` is **not** an actual LIS, only its length is correct.
- Non-decreasing variant: switch to `upper_bound`.
- Max Sum Increasing Subsequence (#220) is the same loop with sums instead of lengths.

## Interview Follow-ups

- Print the LIS: store a `parent[i]` in the O(n²) DP.
- Number of LIS (LeetCode 673): keep a `count[i]` alongside `dp[i]`.
- Russian Doll Envelopes: sort by width asc, height desc, then LIS on heights.
- Longest bitonic subsequence: LIS from left + LIS from right.
