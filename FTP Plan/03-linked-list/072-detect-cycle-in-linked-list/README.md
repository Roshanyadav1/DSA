---
title: "Detect cycle in linked list"
number: 72
slug: 072-detect-cycle-in-linked-list
level: Basic
visualizer: fast-slow-pointers
related: dsa/09-linked-list/problems/02-linked-list-cycle
difficulty: Easy
patterns: [fast-slow-pointers, linked-list]
link: https://leetcode.com/problems/linked-list-cycle/
---

> 📖 Full deep-dive with more approaches: [Linked List Cycle](../../../dsa/09-linked-list/problems/02-linked-list-cycle/)

## Problem

Given the `head` of a singly linked list, return `true` if some node can be reached again by following `next` pointers (the list has a cycle), otherwise `false`.

- **Input:** `head` (in tests, `pos` is the index the tail links back to, `-1` for none)
- **Output:** boolean

## Example

```text
Input:  3 -> 2 -> 0 -> -4 -> (back to 2)     pos = 1
Output: true

Input:  1 -> 2 -> 3                          pos = -1
Output: false
```

## Approach

**Intuition:** two runners on a circular track. If one runs twice as fast, it gains one step per move on the slower one, so inside a loop it must eventually land on the same node. On a straight track the fast runner simply reaches the end.

Brute force: store every visited node address in an `unordered_set`; a repeat means a cycle. O(n) time, O(n) space.

Optimal (Floyd's tortoise and hare):
1. `slow = fast = head`.
2. While `fast && fast->next`: `slow` moves 1, `fast` moves 2.
3. If `slow == fast`, return `true`.
4. Loop ends -> return `false`.

## Dry Run

`3 -> 2 -> 0 -> -4 -> (2)`:

| Step | slow | fast | met? |
|------|------|------|------|
| 0 | 3 | 3 | - |
| 1 | 2 | 0 | no |
| 2 | 0 | 2 | no |
| 3 | -4 | -4 | yes -> true |

## Complexity

- **Time:** O(n), fast closes the gap by one node per step, so they meet within one loop length after slow enters.
- **Space:** O(1), two pointers.

## Edge Cases

- Empty list or a single node with no self-loop: `false`.
- Single node pointing to itself: `true`.
- Cycle that starts at the head (tail -> head).

## Tips & Tricks

- "Cycle", "loop", "O(1) memory" in a linked-list question means Floyd.
- Loop condition is `fast && fast->next`; checking only `fast` crashes on `fast->next->next`.
- Compare **pointers**, never values (values can repeat).
- Check for meeting *after* moving, not before (they start equal).

## Interview Follow-ups

- Return the node where the cycle starts (LeetCode 142, see problem #89).
- Find the length of the cycle (keep one pointer fixed, count steps around).
- Remove the loop (problem #89).
- Happy Number (LeetCode 202) uses the same idea on a number sequence.
