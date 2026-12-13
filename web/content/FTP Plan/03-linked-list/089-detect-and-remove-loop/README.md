---
title: "Detect and remove loop"
number: 89
slug: 089-detect-and-remove-loop
level: Advanced
visualizer: fast-slow-pointers
difficulty: Medium
patterns: [fast-slow-pointers, floyd-cycle, linked-list]
link: https://www.geeksforgeeks.org/problems/remove-loop-in-linked-list/1
---

## Problem

A singly linked list may contain a loop (the last node points back to some earlier node). Detect the loop and, if present, remove it by setting the last node's `next` to `nullptr`, so the list becomes linear with all nodes kept in order.

- **Input:** `head` (in tests, `pos` = index the tail links back to, `-1` for none)
- **Output:** the same list without a loop (return whether a loop was found)

## Example

```text
Input:  1 -> 3 -> 4 -> 2 -> (back to 3)     pos = 1
Output: 1 -> 3 -> 4 -> 2                     (loop removed)

Input:  1 -> 2 -> 3 -> (back to 1)           pos = 0
Output: 1 -> 2 -> 3
```

## Approach

**Intuition:** Floyd's algorithm does three jobs.
- **Detect:** slow (1 step) and fast (2 steps) meet inside the loop (see #72).
- **Find the start:** let `a` = distance head -> loop start, `b` = start -> meeting point, `L` = loop length. Fast walked twice as far: `2(a + b) = a + b + mL`, so `a = mL - b`. That means walking `a` steps from the meeting point also lands on the start. Reset one pointer to `head`, move both 1 step at a time; they meet at the start.
- **Remove:** walk from the start around the loop until `node->next == start`; that node is the tail. Set `tail->next = nullptr`.

Brute force: store visited nodes in an `unordered_set`; the first node whose `next` is already in the set is the tail, cut there. O(n) time, O(n) space.

Optimal steps:
1. Run slow/fast; if they never meet, return `false`.
2. `slow = head`; move both by 1 until `slow == fast` -> `start`.
3. `last = start`; while `last->next != start`, advance.
4. `last->next = nullptr`; return `true`.

## Dry Run

`1 -> 3 -> 4 -> 2 -> (3)`:

| Phase | slow | fast | note |
|-------|------|------|------|
| detect 1 | 3 | 4 | |
| detect 2 | 4 | 3 | |
| detect 3 | 2 | 2 | meet |
| find start | 1 -> 3 | 2 -> 3 | both 1 step; meet at start = 3 |
| find last | 3 -> 4 -> 2 | | 2->next == 3 |
| cut | | | 2->next = null |

## Complexity

- **Time:** O(n), each phase walks at most the list length.
- **Space:** O(1).

## Edge Cases

- No loop: return `false`, list untouched.
- Loop starts at the head (`pos = 0`): the "find start" phase meets at the head immediately; step 3 handles it.
- Self-loop on one node (`last` is `start` itself).
- Whole list is the loop.

## Tips & Tricks

- Remember the 3 phases: **meet, reset to head, walk to the node before start**.
- The `a = mL - b` identity is the "why"; interviewers often ask for it.
- A shortcut that only works when the loop does not start at the head: "move both until `slow->next == fast->next`". It breaks for `pos = 0`, so prefer the version above.
- Never print or free a list before removing the loop.

## Interview Follow-ups

- Return the loop start only (LeetCode 142).
- Count the loop length (fix one pointer at the meeting point and count steps around).
- Find the duplicate number in an array (LeetCode 287) treats indices as `next` pointers and uses this exact algorithm.
