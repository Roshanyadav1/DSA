---
title: "Maximum product subarray"
number: 25
slug: 025-maximum-product-subarray
level: Intermediate
difficulty: Medium
patterns: [dynamic-programming, kadane]
link: https://leetcode.com/problems/maximum-product-subarray/
---

## Problem

Given an integer array `nums`, find the **contiguous**, non-empty subarray with the largest
product and return that product.

- Input: `vector<int> nums` (may contain negatives and zeros)
- Output: the maximum product

## Example

```text
Input:  nums = [2, 3, -2, 4]
Output: 6          ([2, 3])

Input:  nums = [-2, 3, -4]
Output: 24         (the whole array: two negatives cancel)
```

## Approach

**Intuition.** Kadane for sums keeps only the best sum ending here. For products that fails,
because a **negative** number turns the *smallest* (most negative) product into the *largest*.
So track both the maximum and minimum product of a subarray ending at `i`. When `nums[i]` is
negative, the two swap roles. A zero resets both to 0, and the next element restarts fresh
because we always consider "start a new subarray at `nums[i]`".

Brute force: try every subarray and multiply, O(n²).

1. `curMax = curMin = best = nums[0]`.
2. For each `x = nums[i]`, `i ≥ 1`:
   - If `x < 0`, `swap(curMax, curMin)`.
   - `curMax = max(x, curMax * x)`, `curMin = min(x, curMin * x)`.
   - `best = max(best, curMax)`.
3. Return `best`.

## Dry Run

`nums = [-2, 3, -4]`

| i | x | swap? | curMax | curMin | best |
|---|---|-------|--------|--------|------|
| 0 | -2 | - | -2 | -2 | -2 |
| 1 | 3 | no | max(3, -6)=3 | min(3, -6)=-6 | 3 |
| 2 | -4 | yes (max=-6, min=3) | max(-4, 24)=24 | min(-4, -12)=-12 | 24 |

## Complexity

- **Time:** O(n). One pass.
- **Space:** O(1). Three running values.

## Edge Cases

- Single element, including a single negative: `[-3]` → -3.
- Zeros split the array: `[-2, 0, -1]` → 0.
- Odd number of negatives: drop the first or last negative.
- Overflow: products grow fast; use `long long` (or `double`) for intermediate values.

## Tips & Tricks

- Recognize it: "max subarray **product**" → Kadane with **max and min** tracking.
- Remember: "a negative flips max and min", so swap before multiplying.
- Alternative trick: max of prefix products and suffix products (reset to 1 after a 0).
- Common mistake: initializing `best = 0` fails for `[-3]`.
- Compute the new max and min from the **old** values (swap first, or use temps).

## Interview Follow-ups

- Return the subarray itself (track start index when `curMax` restarts at `x`).
- Maximum product of three numbers (sort or track top 3 and bottom 2).
- Longest subarray with positive product (LeetCode 1567).
- Count subarrays with product less than `k` (sliding window, positive numbers).
