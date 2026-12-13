---
title: "Merge two sorted linked lists"
number: 74
slug: 074-merge-two-sorted-linked-lists
level: Basic
related: dsa/09-linked-list/problems/03-merge-two-sorted-lists
difficulty: Easy
patterns: [dummy-node, two-pointers, linked-list]
link: https://leetcode.com/problems/merge-two-sorted-lists/
---

> 📖 Full deep-dive with more approaches: [Merge Two Sorted Lists](../../../dsa/09-linked-list/problems/03-merge-two-sorted-lists/)

## Problem

Given the heads of two lists sorted in non-decreasing order, splice their nodes together into one sorted list and return its head.

- **Input:** `list1`, `list2` (either may be empty)
- **Output:** head of the merged sorted list

## Example

```text
Input:  1 -> 2 -> 4   and   1 -> 3 -> 4
Output: 1 -> 1 -> 2 -> 3 -> 4 -> 4

Input:  (empty)   and   0
Output: 0
```

## Approach

**Intuition:** the smallest remaining element is always at the front of one of the two lists. Take it, attach it to the result, repeat. A **dummy** node removes the "is the result empty?" special case.

Brute force: dump all values into a vector, sort, rebuild. O((n+m) log(n+m)) time, O(n+m) space.

Optimal:
1. `ListNode dummy; tail = &dummy`.
2. While both lists are non-empty, attach the smaller front node to `tail` and advance that list.
3. Attach the remaining list (`tail->next = a ? a : b`).
4. Return `dummy.next`.

## Dry Run

`a = 1,2,4`, `b = 1,3,4`:

| Step | a front | b front | take | result |
|------|---------|---------|------|--------|
| 1 | 1 | 1 | a(1) | 1 |
| 2 | 2 | 1 | b(1) | 1 1 |
| 3 | 2 | 3 | a(2) | 1 1 2 |
| 4 | 4 | 3 | b(3) | 1 1 2 3 |
| 5 | 4 | 4 | a(4) | 1 1 2 3 4 |
| end | null | 4 | rest | 1 1 2 3 4 4 |

## Complexity

- **Time:** O(n + m), each node is attached once.
- **Space:** O(1), nodes are re-linked, not copied (recursive version uses O(n + m) stack).

## Edge Cases

- One or both lists empty.
- All of one list smaller than the other: the loop ends quickly and the rest is attached at once.
- Equal values: `<=` keeps the merge stable.

## Tips & Tricks

- **Dummy node** is the #1 linked-list trick: use it whenever the head might change.
- Don't loop over the leftover list; one assignment attaches all of it.
- This is the merge step of merge sort (#87) and the core of merge K lists (#86).

## Interview Follow-ups

- Merge K sorted lists (problem #86).
- Merge in descending order (merge, then reverse, or build by prepending).
- Recursive version: `if (a->val <= b->val) { a->next = merge(a->next, b); return a; }`.
