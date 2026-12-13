---
title: "Kth largest element"
number: 34
slug: 034-kth-largest-element
level: Advanced
visualizer: heap-push-pop
related: dsa/13-heaps/problems/01-kth-largest-element
difficulty: Medium
patterns: [heap, top-k, quickselect]
link: https://leetcode.com/problems/kth-largest-element-in-an-array/
---

> 📖 Full deep-dive with more approaches: [Kth Largest Element in an Array](../../../dsa/13-heaps/problems/01-kth-largest-element/)

## Problem

Given an integer array `nums` and `k`, return the `k`-th largest element in sorted order
(duplicates count, so it is **not** the k-th distinct value).

## Example

```text
Input:  nums = [3, 2, 1, 5, 6, 4], k = 2
Output: 5            (descending: 6 5 4 3 2 1)
```

## Approach

**Brute force:** sort descending and return index `k − 1`, O(n log n).

**Intuition:** we only care about the top `k` values. Keep them in a **min-heap of size k**: its top
is the smallest of the top `k`, which is exactly the k-th largest. Anything smaller than the top can
never enter the top `k`.

1. For each `x`: push into the min-heap.
2. If the heap has more than `k` elements, pop (drop the smallest).
3. Answer is `heap.top()`.

## Dry Run

`nums = [3, 2, 1, 5, 6, 4]`, `k = 2`

| x | heap after push | pop? | heap |
|---|-----------------|------|------|
| 3 | {3} | no | {3} |
| 2 | {2, 3} | no | {2, 3} |
| 1 | {1, 2, 3} | pop 1 | {2, 3} |
| 5 | {2, 3, 5} | pop 2 | {3, 5} |
| 6 | {3, 5, 6} | pop 3 | {5, 6} |
| 4 | {4, 5, 6} | pop 4 | {5, 6} → top **5** |

## Complexity

- **Time:** O(n log k), with n pushes/pops on a heap of size at most k+1.
- **Space:** O(k) for the heap.

## Edge Cases

- `k == 1` → maximum; `k == n` → minimum.
- Duplicates count separately (`[3,3,3], k=2` → 3).
- Negative numbers: no special handling.

## Tips & Tricks

- "k-th largest" → **min**-heap of size k (opposite of what feels natural).
- Quickselect gives average O(n); mention it, but the heap is easier to write bug-free.
- `priority_queue<int, vector<int>, greater<int>>` is a min-heap in C++.
- Common mistake: using a max-heap of all n and popping k−1 times (works, but O(n + k log n) and more memory).

## Interview Follow-ups

- Kth largest in a **stream** (LC 703): keep the same size-k heap.
- Top-k frequent elements (heap on counts).
- Worst-case O(n) selection: median of medians.
