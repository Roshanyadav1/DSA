---
title: "Sliding window maximum using deque"
number: 102
slug: 102-sliding-window-maximum-using-deque
level: Intermediate
related: dsa/05-sliding-window/problems/05-sliding-window-maximum
difficulty: Hard
patterns: [sliding-window, monotonic-deque]
link: https://leetcode.com/problems/sliding-window-maximum/
---

> 📖 Full deep-dive with more approaches: [Sliding Window Maximum](../../../dsa/05-sliding-window/problems/05-sliding-window-maximum/)

## Problem

Given an array `a` and window size `k`, slide the window from left to right one step at a time and
return the maximum of each window (`n - k + 1` values).

## Example

```text
Input:  a = [1, 3, -1, -3, 5, 3, 6, 7], k = 3
Output: [3, 3, 5, 5, 6, 7]
```

## Approach

If a newer element is `>=` an older one, the older one can **never** be a window maximum again,
because it leaves the window first and is not bigger. Throw it away. The survivors form a decreasing
sequence, and the front is the current maximum. A deque lets us drop expired elements from the
front and dominated elements from the back.

Brute force: scan each window. That is O(n·k). A max-heap with lazy deletion is O(n log n).

1. Keep a deque of **indices** with decreasing values.
2. For each `i`:
   - if `dq.front() <= i - k`, pop the front (it is outside the window)
   - while `a[dq.back()] <= a[i]`, pop the back
   - push `i`
   - if `i >= k - 1`, record `a[dq.front()]`

## Dry Run

| i | a[i] | deque (indices → values) | output |
|---|---|---|---|
| 0 | 1 | [0→1] | |
| 1 | 3 | [1→3] | |
| 2 | -1 | [1→3, 2→-1] | 3 |
| 3 | -3 | [1→3, 2→-1, 3→-3] | 3 |
| 4 | 5 | front 1 expired; pop all → [4→5] | 5 |
| 5 | 3 | [4→5, 5→3] | 5 |
| 6 | 6 | [6→6] | 6 |
| 7 | 7 | [7→7] | 7 |

## Complexity

- **Time:** O(n), since every index enters and leaves the deque at most once.
- **Space:** O(k) for the deque (plus O(n - k + 1) for the output).

## Edge Cases

- `k = 1` → the output is the array itself.
- `k = n` → a single value, the global max.
- Duplicates: popping on `<=` keeps the newest copy, which is fine.
- All decreasing: the deque grows to size `k` and expiry does the work.

## Tips & Tricks

- "Max/min of every window of size k" means a **monotonic deque**.
- Store indices, not values, because you need them to detect expiry.
- Order inside the loop: expire the front, clean the back, push, then record.
- For the window minimum, flip the comparison (keep it increasing).

## Interview Follow-ups

- Sliding window minimum, or max − min ≤ limit (LeetCode 1438, two deques).
- Shortest subarray with sum ≥ K, with negatives (LeetCode 862, deque on prefix sums).
- Constrained subsequence sum / jump game VI (deque-optimized DP).
- Streaming version where `k` is a time window.
