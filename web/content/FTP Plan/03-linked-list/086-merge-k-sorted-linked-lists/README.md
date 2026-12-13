---
title: "Merge K sorted linked lists"
number: 86
slug: 086-merge-k-sorted-linked-lists
level: Advanced
related: dsa/13-heaps/problems/03-merge-k-sorted-lists
difficulty: Hard
patterns: [heap, k-way-merge, divide-and-conquer]
link: https://leetcode.com/problems/merge-k-sorted-lists/
---

> 📖 Full deep-dive with more approaches: [Merge k Sorted Lists](../../../dsa/13-heaps/problems/03-merge-k-sorted-lists/)

## Problem

Given an array of `k` linked lists, each sorted ascending, merge them into one sorted list and return its head.

- **Input:** `vector<ListNode*> lists` (some may be empty)
- **Output:** head of the merged list

## Example

```text
Input:  [1 -> 4 -> 5,  1 -> 3 -> 4,  2 -> 6]
Output: 1 -> 1 -> 2 -> 3 -> 4 -> 4 -> 5 -> 6

Input:  []
Output: (empty)
```

## Approach

**Intuition:** the next node of the answer is always the smallest of the `k` current heads. A min-heap gives that smallest head in O(log k). After taking a node, its successor becomes that list's new head and joins the heap.

Brute force: merge lists one by one into an accumulator: O(N * k). Or collect all values and sort: O(N log N).

Optimal (min-heap):
1. Push every non-null head into a min-heap ordered by `val`.
2. Pop the smallest node, append it to `tail`.
3. If it has a `next`, push that.
4. Repeat until the heap is empty; return `dummy.next`.

Alternative (divide and conquer): merge lists in pairs (`0+1, 2+3, ...`), then pairs of results, like merge sort. Also O(N log k), with no heap (only the array of list heads). Both are in `solution.cpp`.

## Dry Run

Lists `[1,4,5] [1,3,4] [2,6]`:

| Pop | heap after push | result |
|-----|-----------------|--------|
| 1 (L1) | 1, 2, 4 | 1 |
| 1 (L2) | 2, 3, 4 | 1 1 |
| 2 (L3) | 3, 4, 6 | 1 1 2 |
| 3 (L2) | 4, 4, 6 | 1 1 2 3 |
| 4, 4, 5, 6 | ... | 1 1 2 3 4 4 5 6 |

## Complexity

- **Time:** O(N log k), N total nodes, each pushed and popped once in a heap of size at most k.
- **Space:** O(k) for the heap (divide and conquer needs no heap, just the array of heads).

## Edge Cases

- `lists` empty, or all lists empty: return `nullptr`.
- `k == 1`: the list itself.
- Lists of very different lengths.

## Tips & Tricks

- "Merge K sorted ..." (lists, arrays, streams) -> min-heap of k heads.
- C++ `priority_queue` is a **max**-heap; use a comparator returning `a->val > b->val`.
- Never push `nullptr` into the heap.
- Sequential merging is O(N * k); explain why pairing fixes it (log k rounds).

## Interview Follow-ups

- K-th smallest element in a sorted matrix (LeetCode 378), same heap idea.
- Smallest range covering elements from K lists (LeetCode 632).
- Merge K sorted arrays (store `(value, array, index)` in the heap).
