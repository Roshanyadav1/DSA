---
title: "Sort a linked list (Merge Sort)"
number: 87
slug: 087-sort-a-linked-list
level: Advanced
difficulty: Medium
patterns: [merge-sort, fast-slow-pointers, divide-and-conquer]
link: https://leetcode.com/problems/sort-list/
---

## Problem

Given the `head` of a linked list, return the list sorted in ascending order. Target O(n log n) time.

- **Input:** `head`
- **Output:** head of the sorted list

## Example

```text
Input:  4 -> 2 -> 1 -> 3
Output: 1 -> 2 -> 3 -> 4

Input:  -1 -> 5 -> 3 -> 4 -> 0
Output: -1 -> 0 -> 3 -> 4 -> 5
```

## Approach

**Intuition:** merge sort is the natural sort for linked lists. Its merge step only needs sequential access and re-links nodes with O(1) extra space (no temp array like with arrays), and the split step is just "find the middle and cut". Quicksort is awkward on lists and heap sort needs random access.

Brute force: copy values to a vector, `sort`, write back. O(n log n) time but O(n) space; usually not what the interviewer wants.

Optimal (top-down merge sort):
1. Base case: 0 or 1 node -> already sorted.
2. Find the **first** middle: `slow = head`, `fast = head->next`, advance while `fast && fast->next`.
3. `right = slow->next; slow->next = nullptr` (cut).
4. Return `merge(sortList(head), sortList(right))` using the two-list merge from #74.

## Dry Run

`4 2 1 3`:

| Level | split | after sorting halves | merged |
|-------|-------|----------------------|--------|
| 0 | [4 2] [1 3] | [2 4] [1 3] | 1 2 3 4 |
| 1 (left) | [4] [2] | [4] [2] | 2 4 |
| 1 (right) | [1] [3] | [1] [3] | 1 3 |

## Complexity

- **Time:** O(n log n): log n levels of splitting, O(n) merge work per level.
- **Space:** O(log n) recursion stack. (Bottom-up iterative merge sort achieves true O(1).)

## Edge Cases

- Empty list or one node.
- Two nodes: the split must produce 1 + 1. Starting `fast` at `head` (second middle) would return the same 2-node list forever -> infinite recursion. Start `fast = head->next`.
- Already sorted / reverse sorted / all equal values.
- Negative numbers.

## Tips & Tricks

- "Sort a linked list in O(n log n)" -> merge sort, every time.
- Three reusable pieces: **find middle (#73), cut, merge (#74)**.
- Don't forget `slow->next = nullptr`; without the cut, the left half still contains the right half.
- The first-middle rule is the most common bug in this problem.

## Interview Follow-ups

- O(1) space: bottom-up merge sort, merging runs of size 1, 2, 4, ... iteratively.
- Insertion sort on a linked list (LeetCode 147), O(n^2).
- Sort a list of 0s, 1s and 2s (counting or three chains).
- Sort a list that is sorted by absolute value (reverse-insert the negatives at the head).
