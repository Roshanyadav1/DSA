---
title: "Sliding window maximum"
number: 32
slug: 032-sliding-window-maximum
level: Advanced
related: dsa/05-sliding-window/problems/05-sliding-window-maximum
difficulty: Hard
patterns: [sliding-window, monotonic-deque]
link: https://leetcode.com/problems/sliding-window-maximum/
---

> 📖 Full deep-dive with more approaches: [Sliding Window Maximum](../../../dsa/05-sliding-window/problems/05-sliding-window-maximum/)

## Problem

Given an array `nums` and a window size `k`, slide the window from left to right one step at a time
and return the **maximum** of every window (`n − k + 1` values).

## Example

```text
Input:  nums = [1, 3, -1, -3, 5, 3, 6, 7], k = 3
Output: [3, 3, 5, 5, 6, 7]
```

## Approach

**Brute force:** scan each window, O(n·k).

**Intuition:** once a larger element arrives, every smaller element before it can **never** be a
window maximum again (the newcomer is bigger and stays longer). So keep a deque of indices whose
values are **decreasing**; the front is always the current maximum.

1. For each `i`: pop the front if it is out of the window (`dq.front() <= i − k`).
2. Pop from the back while `nums[back] <= nums[i]`, then push `i`.
3. Once `i >= k − 1`, record `nums[dq.front()]`.

## Dry Run

| i | nums[i] | deque (values) after push | output |
|---|---------|---------------------------|--------|
| 0 | 1 | [1] | |
| 1 | 3 | [3] | |
| 2 | -1 | [3, -1] | 3 |
| 3 | -3 | [3, -1, -3] | 3 |
| 4 | 5 | [5] (3 expired, rest popped) | 5 |
| 5 | 3 | [5, 3] | 5 |
| 6 | 6 | [6] | 6 |
| 7 | 7 | [7] | 7 |

## Complexity

- **Time:** O(n), since every index is pushed and popped at most once.
- **Space:** O(k) for the deque (plus the output).

## Edge Cases

- `k == 1`: output is the array itself.
- `k == n`: a single value, the global max.
- Duplicates: popping with `<=` keeps only the newest copy, which is correct.
- All decreasing input: the deque grows to `k` and expiry does the work.

## Tips & Tricks

- "Max/min of every window of size k" → **monotonic deque**.
- Store **indices**, not values, so you can tell when the front has expired.
- Expire from the front, maintain order at the back.
- Common mistake: recording output before the first window is full.

## Interview Follow-ups

- Sliding window **minimum** (flip the comparison).
- Max of each window for **all** k at once / shortest subarray with sum ≥ K (LC 862 uses the same deque).
- Do it with a max-heap of (value, index) in O(n log n) and compare.
