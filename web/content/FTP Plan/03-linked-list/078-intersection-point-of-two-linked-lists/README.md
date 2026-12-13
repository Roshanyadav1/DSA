---
title: "Intersection point of two linked lists"
number: 78
slug: 078-intersection-point-of-two-linked-lists
level: Intermediate
difficulty: Easy
patterns: [two-pointers, linked-list]
link: https://leetcode.com/problems/intersection-of-two-linked-lists/
---

## Problem

Two singly linked lists may merge at some node and share all nodes after it (a "Y" shape). Given both heads, return the **first shared node**, or `nullptr` if they never meet. Lists have no cycles and must not be modified.

- **Input:** `headA`, `headB`
- **Output:** pointer to the intersection node, or `nullptr`

## Example

```text
A:       4 -> 1 --+
                  +--> 8 -> 4 -> 5
B:  5 -> 6 -> 1 --+
Output: node 8

A: 2 -> 6 -> 4      B: 1 -> 5
Output: null
```

Note: the two `1` nodes are different nodes with the same value. Intersection is by **address**.

## Approach

**Intuition:** the trouble is that the lists have different lengths before the junction. If pointer `pA` walks A then B, and `pB` walks B then A, both walk exactly `lenA + lenB` nodes, so they hit the junction at the same moment. If there is no junction, both reach `nullptr` together.

Brute force: put every node of A in an `unordered_set`, then walk B and return the first node found. O(m + n) time, O(m) space.

Alternative: compute both lengths, advance the longer list by the difference, then walk together. O(m + n), O(1).

Optimal (pointer switching):
1. `pA = headA`, `pB = headB`.
2. While `pA != pB`: `pA = pA ? pA->next : headB`; `pB = pB ? pB->next : headA`.
3. Return `pA`.

## Dry Run

A = `4 1 8 4 5` (len 5), B = `5 6 1 8 4 5` (len 6):

| Step | pA | pB |
|------|----|----|
| 0 | 4 | 5 |
| 2 | 8 | 1(B) |
| 4 | 5 | 4 |
| 5 | null | 5 |
| 6 | 5(B) | null |
| 7 | 6 | 4(A) |
| 8 | 1(B) | 1(A) |
| 9 | 8 | 8 -> equal, return 8 |

## Complexity

- **Time:** O(m + n), each pointer walks at most both lists once.
- **Space:** O(1), two pointers.

## Edge Cases

- One list empty: return `nullptr` immediately (the loop handles it).
- No intersection: both become `nullptr` at the same time after `m + n` steps.
- Intersection at the very first node (both heads equal).
- Same length lists: they meet in the first pass.

## Tips & Tricks

- "Y-shaped lists", "merge point", "common node" -> this trick.
- Compare **pointers**, not values; equal values do not mean the same node.
- Switch to the *other* list's head when you reach `nullptr`, not when you reach the last node, otherwise the no-intersection case loops forever.
- Remember it as "**walk mine, then yours**".

## Interview Follow-ups

- What if the lists can have cycles? (Detect each loop first; compare loop entries.)
- Return the intersection value from two arrays instead (unrelated, but often confused).
- Find the junction by temporarily making a cycle: link A's tail to B's head and find the cycle start (#89), then undo.
