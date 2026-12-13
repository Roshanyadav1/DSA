---
title: "Max circular subarray sum"
number: 38
slug: 038-max-circular-subarray-sum
level: Advanced
difficulty: Medium
patterns: [kadane, prefix-sum]
link: https://leetcode.com/problems/maximum-sum-circular-subarray/
---

## Problem

Given a **circular** integer array `nums` (the end wraps around to the start), return the maximum
possible sum of a non-empty subarray. Each element may be used at most once.

- Input: integer array `nums` (may contain negatives).
- Output: the maximum subarray sum, where a subarray may wrap from the end to the beginning.

## Example

```text
Input:  nums = [5, -3, 5]
Output: 10           (wrap-around subarray [5, 5])

Input:  nums = [-3, -2, -3]
Output: -2           (all negative: best single element)
```

## Approach

**Brute force:** try every start and every length up to `n` with a running sum, O(n²).

**Intuition:** the best subarray either
- **doesn't wrap**: that's plain Kadane's maximum, or
- **wraps**: then the elements it *skips* form a contiguous middle block. Maximising the wrapped part
  is the same as **minimising** the skipped block, so wrapped best = `total − minSubarraySum`.

One trap: if every number is negative, the minimum subarray is the whole array and
`total − min = 0` would describe an **empty** subarray. In that case return the Kadane max.

1. In one pass track `total`, Kadane max (`curMax`, `maxSum`), and Kadane min (`curMin`, `minSum`).
2. If `maxSum < 0`, return `maxSum` (all negative).
3. Otherwise return `max(maxSum, total − minSum)`.

## Dry Run

`nums = [5, -3, 5]`

| i | x | curMax | maxSum | curMin | minSum | total |
|---|---|--------|--------|--------|--------|-------|
| 0 | 5 | 5 | 5 | 5 | 5 | 5 |
| 1 | -3 | 2 | 5 | -3 | -3 | 2 |
| 2 | 5 | 7 | 7 | 2 | -3 | 7 |

`maxSum = 7`, wrapped = `7 − (−3) = 10` → answer **10**.

## Complexity

- **Time:** O(n), a single pass.
- **Space:** O(1).

## Edge Cases

- All negative: return the largest element (the `maxSum < 0` guard).
- All positive: the whole array; wrapped and normal both give `total`.
- Single element: that element.
- Large sums: use `long long` if values can be big.

## Tips & Tricks

- "Circular" + "max subarray" → **total − min subarray**, plus normal Kadane.
- Run max-Kadane and min-Kadane in the **same loop**; they're symmetric.
- Never forget the all-negative guard; it's the most common bug.
- Alternative mental model: prefix max from the left + suffix sums from the right.

## Interview Follow-ups

- Return the actual start/end indices of the best circular subarray.
- Maximum circular subarray with length at most `k` (prefix sums + monotonic deque on a doubled array).
- Maximum product circular subarray.
- Prove why `total − min` can't count any element twice.
