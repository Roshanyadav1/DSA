---
title: "Kth smallest element (Heap method)"
number: 35
slug: 035-kth-smallest-element
level: Advanced
difficulty: Medium
patterns: [heap, top-k]
link: https://www.geeksforgeeks.org/problems/kth-smallest-element5635/1
---

## Problem

Given an unsorted integer array `arr` and an integer `k` (1 ≤ k ≤ n), return the `k`-th smallest
element (duplicates count separately). Solve it with a **heap**.

- Input: array `arr`, integer `k`.
- Output: the value that would sit at index `k − 1` after sorting ascending.

## Example

```text
Input:  arr = [7, 10, 4, 3, 20, 15], k = 3
Output: 7            (sorted: 3 4 7 10 15 20)

Input:  arr = [7, 10, 4, 20, 15], k = 4
Output: 15
```

## Approach

**Brute force:** sort and return `arr[k − 1]`, O(n log n) time.

**Intuition:** keep only the `k` smallest values seen so far in a **max-heap**. The heap's top is the
largest of those `k`, i.e. the current k-th smallest. When a new value is smaller than the top, it
belongs in the k smallest and the top gets evicted; otherwise it can be ignored.

1. Create a max-heap (`priority_queue<int>`).
2. For each `x`: push it; if the size exceeds `k`, pop the top (largest).
3. After the scan, the heap holds the `k` smallest values; return `top()`.

Alternative: build a min-heap of all `n` values (O(n) heapify) and pop `k − 1` times, O(n + k log n).

## Dry Run

`arr = [7, 10, 4, 3, 20, 15]`, `k = 3`

| x | heap after push | size > k? | heap (max on top) |
|---|-----------------|-----------|-------------------|
| 7 | {7} | no | {7} |
| 10 | {10, 7} | no | {10, 7} |
| 4 | {10, 7, 4} | no | {10, 7, 4} |
| 3 | {10, 7, 4, 3} | pop 10 | {7, 4, 3} |
| 20 | {20, 7, 4, 3} | pop 20 | {7, 4, 3} |
| 15 | {15, 7, 4, 3} | pop 15 | {7, 4, 3} → top **7** |

## Complexity

- **Time:** O(n log k), with one push and at most one pop per element on a heap of size ≤ k+1.
- **Space:** O(k) for the heap.

## Edge Cases

- `k == 1` → minimum of the array; `k == n` → maximum.
- Duplicates: `[2, 2, 1], k = 2` → 2 (each copy counts).
- Negative numbers: no change needed.
- Single-element array with `k = 1`.

## Tips & Tricks

- Mirror rule: k-th **smallest** → **max**-heap of size k; k-th **largest** → min-heap of size k.
- The heap top is the "gatekeeper": a new value only gets in if it beats the top.
- C++ `priority_queue<int>` is already a max-heap; no comparator needed.
- Common mistake: forgetting to pop when size exceeds k, which makes it O(n log n) and returns the max.
- Quickselect (average O(n)) is a good follow-up answer, but the heap is the expected method here.

## Interview Follow-ups

- Kth smallest in a **sorted matrix** (LC 378): heap of row heads, or binary search on value.
- Kth smallest in a **stream**: keep the same size-k max-heap alive.
- K closest points to origin (LC 973): same pattern with distance as the key.
- Do it in average O(n) with quickselect / `nth_element`.
