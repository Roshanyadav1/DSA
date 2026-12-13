---
title: "Reverse nodes in k-group"
number: 88
slug: 088-reverse-nodes-in-k-group
level: Advanced
difficulty: Hard
patterns: [in-place-reversal, dummy-node, linked-list]
link: https://leetcode.com/problems/reverse-nodes-in-k-group/
---

## Problem

Given the `head` of a linked list and an integer `k`, reverse the nodes `k` at a time and return the new head. If the number of remaining nodes at the end is less than `k`, leave them as they are. Only change links, not values.

- **Input:** `head`, `1 <= k <= length`
- **Output:** head of the modified list

## Example

```text
Input:  1 -> 2 -> 3 -> 4 -> 5,  k = 2
Output: 2 -> 1 -> 4 -> 3 -> 5

Input:  1 -> 2 -> 3 -> 4 -> 5,  k = 3
Output: 3 -> 2 -> 1 -> 4 -> 5
```

## Approach

**Intuition:** this is #71 (reverse a list) applied to one window at a time. The bookkeeping is the hard part: for each group we need the node **before** it (`groupPrev`) and the node **after** it (`groupNext`). Reverse the group with `prev` initialised to `groupNext`, so the reversed group's last node already points to the rest of the list. Then attach `groupPrev` to the new first node.

Brute force: copy each group's values into a stack/vector and write them back reversed. O(n) time, O(k) space, and it changes values (not allowed).

Optimal (iterative, O(1) space):
1. `dummy.next = head`, `groupPrev = &dummy`.
2. Loop:
   - Walk `k` steps from `groupPrev` to find `kth`. If it doesn't exist, stop.
   - `groupNext = kth->next`.
   - Reverse nodes from `groupPrev->next` up to `groupNext` with `prev = groupNext`.
   - `oldFirst = groupPrev->next` (now the group's tail); `groupPrev->next = kth`; `groupPrev = oldFirst`.
3. Return `dummy.next`.

## Dry Run

`1 2 3 4 5`, k = 2 (D = dummy):

| Round | groupPrev | kth | groupNext | list after round |
|-------|-----------|-----|-----------|------------------|
| 1 | D | 2 | 3 | D 2 1 3 4 5 |
| 2 | 1 | 4 | 5 | D 2 1 4 3 5 |
| 3 | 3 | none (only 5 left) | - | stop |

Result: `2 1 4 3 5`.

## Complexity

- **Time:** O(n): each node is visited a constant number of times (once to count, once to reverse).
- **Space:** O(1) iterative. (A recursive solution uses O(n/k) stack.)

## Edge Cases

- `k == 1`: list unchanged.
- `k == length`: the whole list is reversed.
- Length not a multiple of `k`: the tail stays in order.
- Single-node list.

## Tips & Tricks

- Recognize "reverse in groups / chunks / every k" -> **dummy + groupPrev + count-then-reverse**.
- Count first, reverse second; otherwise you reverse a short tail you must undo.
- Seeding `prev = groupNext` is the trick that connects the reversed group to the rest for free.
- Draw `groupPrev [a b c] groupNext` before writing code.
- Practice LeetCode 24 (swap pairs, k = 2) and 92 (reverse between) as warm-ups.

## Interview Follow-ups

- Also reverse the leftover tail even if shorter than k (GFG variant).
- Reverse alternate groups of k (reverse, skip, reverse, ...).
- Swap nodes in pairs (LeetCode 24).
- Do it recursively: reverse the first k, then `head->next = reverseKGroup(rest, k)`.
