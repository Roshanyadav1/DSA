---
title: "Remove duplicates from sorted linked list"
number: 75
slug: 075-remove-duplicates-from-sorted-linked-list
level: Basic
difficulty: Easy
patterns: [linked-list, in-place]
link: https://leetcode.com/problems/remove-duplicates-from-sorted-list/
---

## Problem

Given the `head` of a **sorted** singly linked list, delete nodes so that each value appears only once. Return the (same) head of the resulting sorted list.

- **Input:** `head` of a sorted list
- **Output:** head of the list with duplicates removed

## Example

```text
Input:  1 -> 1 -> 2 -> 3 -> 3 -> 3
Output: 1 -> 2 -> 3

Input:  5 -> 5 -> 5
Output: 5
```

## Approach

**Intuition:** because the list is sorted, equal values sit next to each other. So we only ever need to compare a node with its immediate neighbour. If they match, bypass the neighbour.

Brute force: copy unique values into a `set`, rebuild the list. O(n log n) time, O(n) space, and it ignores the sortedness.

Optimal (single pointer):
1. `cur = head`.
2. While `cur && cur->next`:
   - If `cur->next->val == cur->val`: unlink `cur->next` (and `delete` it). **Do not** move `cur`; the new neighbour might also be a duplicate.
   - Else: `cur = cur->next`.
3. Return `head` (the head never changes, since the first occurrence is always kept).

## Dry Run

`1 -> 1 -> 2 -> 3 -> 3 -> 3`:

| Step | cur | cur->next | action | list |
|------|-----|-----------|--------|------|
| 1 | 1 | 1 | delete | 1 2 3 3 3 |
| 2 | 1 | 2 | advance | 1 2 3 3 3 |
| 3 | 2 | 3 | advance | 1 2 3 3 3 |
| 4 | 3 | 3 | delete | 1 2 3 3 |
| 5 | 3 | 3 | delete | 1 2 3 |
| 6 | 3 | null | stop | 1 2 3 |

## Complexity

- **Time:** O(n), every comparison either deletes a node or advances `cur`.
- **Space:** O(1), done in place.

## Edge Cases

- Empty list or single node: return as is.
- All values equal: only the first node survives.
- No duplicates: list unchanged.
- Runs of 3+ equal values (the reason we don't advance after deleting).

## Tips & Tricks

- "Sorted" + "duplicates" -> compare with the neighbour only, no hash set needed.
- Advancing `cur` after a deletion is the classic bug: it skips the second duplicate in a run of three.
- In C++, `delete` the unlinked node to avoid leaks (LeetCode does not require it, interviewers notice it).
- Head never changes here, so no dummy node is needed (it is needed in the follow-up).

## Interview Follow-ups

- Remove **all** nodes that have duplicates, keep only distinct values (LeetCode 82): needs a dummy node and a `prev` pointer.
- Unsorted list: use an `unordered_set` of seen values, O(n) time and space.
- Same idea on an array: Remove Duplicates from Sorted Array (LeetCode 26).
