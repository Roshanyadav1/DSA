---
title: "Flatten a linked list"
number: 80
slug: 080-flatten-a-linked-list
level: Intermediate
difficulty: Medium
patterns: [merge-sorted-lists, recursion, linked-list]
link: https://www.geeksforgeeks.org/problems/flattening-a-linked-list/1
---

## Problem

Each node has two pointers: `next` (to the head of the next vertical list) and `bottom` (down its own vertical list). Every vertical list is sorted. Flatten the whole structure into **one sorted list linked through `bottom`** and return its head.

- **Input:** head of the top row
- **Output:** head of a single sorted `bottom`-linked list

## Example

```text
5 -> 10 -> 19 -> 28
|    |     |     |
7    20    22    35
|          |     |
8          50    40
|                |
30               45

Output: 5 -> 7 -> 8 -> 10 -> 19 -> 20 -> 22 -> 28 -> 30 -> 35 -> 40 -> 45 -> 50
```

## Approach

**Intuition:** each column is already a sorted list, so the task is "merge k sorted lists" where the lists hang off a `next` chain. Recursion makes it tidy: flatten everything to the right into one sorted list, then merge the current column into it. Merging two sorted lists is problem #74.

Brute force: collect all values in a vector, sort, rebuild. O(N log N) time, O(N) space.

Optimal (merge from the right):
1. If `root` is null or `root->next` is null, return `root`.
2. `rest = flatten(root->next)`.
3. Return `merge(root, rest)`, a standard two-list merge using `bottom` pointers (set `next` to null on the result nodes).

Alternative: a min-heap of column heads gives O(N log k), like #86.

## Dry Run

Columns `C1=[5,7,8,30]`, `C2=[10,20]`, `C3=[19,22,50]`, `C4=[28,35,40,45]`:

| Call | merges | result |
|------|--------|--------|
| flatten(C4) | base case | 28 35 40 45 |
| flatten(C3) | C3 + above | 19 22 28 35 40 45 50 |
| flatten(C2) | C2 + above | 10 19 20 22 28 35 40 45 50 |
| flatten(C1) | C1 + above | 5 7 8 10 19 20 22 28 30 35 40 45 50 |

## Complexity

- **Time:** O(N * k) worst case, N total nodes and k columns: each merge walks the growing result.
- **Space:** O(k) recursion stack (merging itself is in place).

## Edge Cases

- Empty input or a single column: already flat.
- Columns of length 1.
- Duplicate values across columns (`<=` keeps the merge stable).

## Tips & Tricks

- Recognize: "next + bottom pointers, each column sorted" = merge k sorted lists in disguise.
- Reuse your merge-two-lists code, just with `bottom` instead of `next`.
- Clear `next` on the output nodes; the expected output uses only `bottom`.
- Don't confuse with LeetCode 430 (flatten a **multilevel doubly** linked list), which is a DFS splice, not a merge.

## Interview Follow-ups

- Use a min-heap to get O(N log k) (same as #86).
- Merge pairwise (divide and conquer) instead of right-to-left.
- LeetCode 430: flatten a multilevel doubly linked list with `child` pointers (preserve order, not sorted).
- Flatten a binary tree to a linked list (LeetCode 114).
