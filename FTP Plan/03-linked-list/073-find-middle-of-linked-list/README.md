---
title: "Find middle of linked list"
number: 73
slug: 073-find-middle-of-linked-list
level: Basic
related: dsa/09-linked-list/problems/04-middle-of-linked-list
difficulty: Easy
patterns: [fast-slow-pointers, linked-list]
link: https://leetcode.com/problems/middle-of-the-linked-list/
---

> 📖 Full deep-dive with more approaches: [Middle of the Linked List](../../../dsa/09-linked-list/problems/04-middle-of-linked-list/)

## Problem

Given the `head` of a non-empty singly linked list, return the middle node. If there are two middle nodes (even length), return the **second** one.

- **Input:** `head`
- **Output:** pointer to the middle node

## Example

```text
Input:  1 -> 2 -> 3 -> 4 -> 5
Output: 3

Input:  1 -> 2 -> 3 -> 4 -> 5 -> 6
Output: 4   (second of the two middles 3 and 4)
```

## Approach

**Intuition:** if `fast` moves two steps for every one step of `slow`, then when `fast` reaches the end, `slow` has travelled exactly half way.

Brute force: count the length `n` in one pass, then walk `n / 2` steps. O(n) time, O(1) space, but two passes.

Optimal (one pass):
1. `slow = fast = head`.
2. While `fast && fast->next`: `slow = slow->next`, `fast = fast->next->next`.
3. Return `slow`.

## Dry Run

`1 -> 2 -> 3 -> 4 -> 5 -> 6`:

| Step | slow | fast |
|------|------|------|
| 0 | 1 | 1 |
| 1 | 2 | 3 |
| 2 | 3 | 5 |
| 3 | 4 | null -> stop |

Answer: 4.

## Complexity

- **Time:** O(n), fast walks the list once.
- **Space:** O(1), two pointers.

## Edge Cases

- One node: that node is the middle.
- Two nodes: returns the second node.
- Need the **first** middle instead? Use `while (fast->next && fast->next->next)`.

## Tips & Tricks

- "Middle", "half", "split the list" -> slow/fast pointers.
- Memorize both loop conditions: `fast && fast->next` gives the second middle, `fast->next && fast->next->next` gives the first.
- Merge sort on lists (#87) needs the **first** middle so a 2-node list splits into 1 + 1.
- Palindrome check (#82) starts with this step.

## Interview Follow-ups

- Delete the middle node (LeetCode 2095): stop one node earlier.
- Split the list into two halves (used in #82 and #87).
- Find the node at 1/3 of the list (fast moves 3 steps).
