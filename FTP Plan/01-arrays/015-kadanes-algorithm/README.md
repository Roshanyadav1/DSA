---
title: "Kadane’s Algorithm (max subarray sum)"
number: 15
slug: 015-kadanes-algorithm
level: Intermediate
visualizer: kadane
related: dsa/01-arrays/problems/04-maximum-subarray
difficulty: Medium
patterns: [kadane, dynamic-programming]
link: https://leetcode.com/problems/maximum-subarray/
---

> 📖 Full deep-dive with more approaches: [Maximum Subarray](../../../dsa/01-arrays/problems/04-maximum-subarray/)

## Problem

Given an integer array `nums` (with at least one element), find the **contiguous** non-empty
subarray with the largest sum and return that sum.

- Input: `nums`
- Output: the maximum subarray sum

## Example

```text
Input:  nums = [-2, 1, -3, 4, -1, 2, 1, -5, 4]
Output: 6          (subarray [4, -1, 2, 1])

Input:  nums = [-3, -1, -2]
Output: -1
```

## Approach

Brute force: try every `(i, j)` with a running sum, O(n²).

Intuition: let `cur` be the best sum of a subarray that **ends at index i**. At each element there
are only two choices: extend the previous subarray (`cur + x`) or start fresh at `x`. A negative
running sum only hurts whatever comes after it, so you drop it and restart.

1. `cur = best = nums[0]`.
2. For `i = 1..n-1`: `cur = max(nums[i], cur + nums[i])`, then `best = max(best, cur)`.
3. Return `best`.

## Dry Run

`nums = [-2, 1, -3, 4, -1, 2, 1, -5, 4]`

| i | x | cur | best |
|---|---|---|---|
| 0 | -2 | -2 | -2 |
| 1 | 1 | 1 (restart) | 1 |
| 2 | -3 | -2 | 1 |
| 3 | 4 | 4 (restart) | 4 |
| 4 | -1 | 3 | 4 |
| 5 | 2 | 5 | 5 |
| 6 | 1 | 6 | **6** |
| 7 | -5 | 1 | 6 |
| 8 | 4 | 5 | 6 |

## Complexity

- Time: **O(n)**, a single pass.
- Space: **O(1)**, two variables.

## Edge Cases

- All negative: the answer is the largest single element. Initialise with `nums[0]`, not `0`.
- Single element.
- Large sums: use `long long` if values times `n` can exceed `int`.

## Tips & Tricks

- Signal: "maximum sum of a contiguous subarray" means Kadane.
- Memory hook: "extend or restart" at every index.
- To return the subarray, remember `start` when you restart and save `(start, i)` when `best` improves.
- Common mistake: `cur = max(0, cur + x)` with `best = 0` fails on all-negative arrays.

## Interview Follow-ups

- Return the start and end indices of the subarray.
- Maximum circular subarray sum (problem #38).
- Maximum product subarray (problem #25).
- Divide-and-conquer O(n log n) version, or a segment tree for range queries.
