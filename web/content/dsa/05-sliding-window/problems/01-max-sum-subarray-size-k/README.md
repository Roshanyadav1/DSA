---
title: Maximum Sum Subarray of Size K
slug: max-sum-subarray-size-k
difficulty: Easy
order: 1
patterns: [sliding-window, fixed-window, array]
companies: [Amazon, Microsoft, Adobe]
leetcode: https://www.geeksforgeeks.org/problems/max-sum-subarray-of-size-k5313/1
visualizer: sliding-window-max-sum
---

## Problem

Given an array of integers `arr` and an integer `k`, find the **maximum sum** of any contiguous
subarray that has **exactly `k`** elements.

## Examples

```text
Input:  arr = [100, 200, 300, 400], k = 2
Output: 700
Explanation: windows are [100,200]=300, [200,300]=500, [300,400]=700. Max = 700.
```

```text
Input:  arr = [2, 1, 5, 1, 3, 2], k = 3
Output: 9
Explanation: [5, 1, 3] sums to 9.
```

```text
Input:  arr = [1, -2, 3, -1, 2], k = 2
Output: 2
Explanation: windows are [1,-2]=-1, [-2,3]=1, [3,-1]=2, [-1,2]=1. Max = 2.
```

## Constraints

- `1 <= k <= arr.length <= 10^6`
- `-10^4 <= arr[i] <= 10^4` (the sum can exceed 32-bit for big inputs in variants → use `long long`)

## Intuition

The phrase **"contiguous subarray of size k"** is the textbook signal for a *fixed-size sliding
window*. Two neighbouring windows share `k − 1` elements:

```text
[2 1 5] 1 3 2      sum = 8
 2[1 5 1]3 2       sum = 8 − 2 + 1 = 7
```

So instead of summing `k` numbers again, subtract the one that left and add the one that entered.

## Approach 1: Brute Force

For each start index `i` from `0` to `n−k`, sum `arr[i..i+k−1]` with an inner loop and keep the max.

- Time: **O(n·k)** — `n−k+1` windows × `k` additions.
- Space: **O(1)**.

## Approach 2: Optimal

1. Keep `windowSum = 0` and `best = -infinity`.
2. For each `right` from `0` to `n−1`:
   1. Add `arr[right]` to `windowSum` (element enters).
   2. If `right >= k−1`, the window `[right−k+1, right]` has exactly `k` elements:
      - update `best = max(best, windowSum)`;
      - subtract `arr[right−k+1]` (the leftmost element leaves before the next step).
3. Return `best`.

## Dry Run

`arr = [100, 200, 300, 400], k = 2`

| right | arr[right] | windowSum after add | window | best | subtract (leaves) | windowSum after |
|---|---|---|---|---|---|---|
| 0 | 100 | 100 | not full | -∞ | – | 100 |
| 1 | 200 | 300 | [100,200] | 300 | 100 | 200 |
| 2 | 300 | 500 | [200,300] | 500 | 200 | 300 |
| 3 | 400 | 700 | [300,400] | **700** | 300 | 400 |

Answer: **700**.

## Complexity

- **Time: O(n)** — each element is added once and subtracted once.
- **Space: O(1)** — only a couple of variables.

## Edge Cases

- `k == n` → the only window is the whole array.
- `k == 1` → answer is the max element.
- All negative numbers → initialise `best` to `LLONG_MIN`, **not 0**.
- Large values → sum in `long long`.

## Follow-ups & Interview Tips

- *Return the subarray itself?* Track the `right` index when `best` updates; start = `right−k+1`.
- *Maximum average of size k?* Same thing; divide the best sum by `k` at the end (LeetCode 643).
- *Window size not given, but sum must be ≥ target?* That becomes a **variable** window (next problems).
- Say out loud: "neighbouring windows overlap in k−1 elements, so I reuse the sum."

## Related Problems

- [Maximum Average Subarray I](https://leetcode.com/problems/maximum-average-subarray-i/)
- [Minimum Size Subarray Sum](../03-minimum-size-subarray-sum/)
- [Sliding Window Maximum](../05-sliding-window-maximum/)
- [Number of Sub-arrays of Size K and Average ≥ Threshold](https://leetcode.com/problems/number-of-sub-arrays-of-size-k-and-average-greater-than-or-equal-to-threshold/)
