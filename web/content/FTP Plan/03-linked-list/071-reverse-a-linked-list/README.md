---
title: "Reverse a linked list"
number: 71
slug: 071-reverse-a-linked-list
level: Basic
visualizer: reverse-linked-list
related: dsa/09-linked-list/problems/01-reverse-linked-list
difficulty: Easy
patterns: [in-place-reversal, linked-list]
link: https://leetcode.com/problems/reverse-linked-list/
---

> 📖 Full deep-dive with more approaches: [Reverse Linked List](../../../dsa/09-linked-list/problems/01-reverse-linked-list/)

## Problem

Given the `head` of a singly linked list, reverse it in place and return the new head.

- **Input:** `head` of a list (possibly empty)
- **Output:** head of the reversed list

## Example

```text
Input:  1 -> 2 -> 3 -> 4 -> 5
Output: 5 -> 4 -> 3 -> 2 -> 1

Input:  (empty)
Output: (empty)
```

## Approach

**Intuition:** reversing a list just means every `next` arrow points the other way. Walk the list once and flip one arrow per step. You must save `cur->next` *before* flipping it, or you lose the rest of the list.

Brute force: copy values into a vector and write them back reversed, O(n) time and O(n) space.

Optimal (three pointers):
1. `prev = nullptr`, `cur = head`.
2. While `cur`: `nxt = cur->next`; `cur->next = prev`; `prev = cur`; `cur = nxt`.
3. Return `prev` (the old tail).

Recursive version: reverse `head->next` first, then `head->next->next = head; head->next = nullptr`.

## Dry Run

List `1 -> 2 -> 3`:

| Step | cur | nxt | link flipped | prev |
|------|-----|-----|--------------|------|
| 1 | 1 | 2 | 1 -> null | 1 |
| 2 | 2 | 3 | 2 -> 1 | 2 |
| 3 | 3 | null | 3 -> 2 | 3 |
| end | null | - | - | 3 (new head) |

## Complexity

- **Time:** O(n), each node is visited once.
- **Space:** O(1) iterative (three pointers); O(n) recursive because of the call stack.

## Edge Cases

- Empty list: return `nullptr`.
- Single node: returned unchanged.
- Very long lists: prefer the iterative version (recursion can overflow the stack).

## Tips & Tricks

- Memorize the 4-line loop: **save, flip, advance prev, advance cur**.
- Return `prev`, not `cur` (`cur` is `nullptr` at the end).
- Draw three boxes on paper the first few times; pointer order is the whole problem.
- This loop is a building block for palindrome check, k-group reversal and reorder list.

## Interview Follow-ups

- Reverse only positions `left..right` (LeetCode 92).
- Reverse in groups of k (problem #88).
- Do it recursively, then explain why the iterative version is safer.
- Reverse a doubly linked list (swap `prev` and `next` in every node).
