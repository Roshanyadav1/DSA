---
title: "Rotate linked list"
number: 81
slug: 081-rotate-linked-list
level: Intermediate
difficulty: Medium
patterns: [linked-list, ring-and-cut]
link: https://leetcode.com/problems/rotate-list/
---

## Problem

Given the `head` of a linked list and an integer `k >= 0`, rotate the list to the **right** by `k` places (each rotation moves the last node to the front). Return the new head.

- **Input:** `head`, `k` (can be much larger than the length)
- **Output:** head of the rotated list

## Example

```text
Input:  1 -> 2 -> 3 -> 4 -> 5,  k = 2
Output: 4 -> 5 -> 1 -> 2 -> 3

Input:  0 -> 1 -> 2,  k = 4
Output: 2 -> 0 -> 1     (4 % 3 = 1 rotation)
```

## Approach

**Intuition:** rotating right by `k` just means the last `k % n` nodes move to the front. Rotating by `n` is a full circle, so reduce `k` first. Then join the tail to the head to form a ring, and cut it at the right place: the new tail is `n - k - 1` steps from the old head.

Brute force: perform `k` single rotations (find the second-last node each time). O(n * k) time, too slow for large `k`.

Optimal:
1. If the list has 0 or 1 nodes, return it.
2. Walk to the tail, counting `n`.
3. `k %= n`; if `k == 0` return `head`.
4. `tail->next = head` (ring).
5. Walk `n - k - 1` steps from `head` to get `newTail`; `newHead = newTail->next`.
6. `newTail->next = nullptr`; return `newHead`.

## Dry Run

`1 2 3 4 5`, k = 2:

| Variable | Value |
|----------|-------|
| n | 5 |
| k % n | 2 |
| ring | 5 -> 1 |
| steps to new tail | 5 - 2 - 1 = 2 -> node 3 |
| newHead | 4 |
| result | 4 5 1 2 3 |

## Complexity

- **Time:** O(n), one pass for the length, at most one more to the cut point.
- **Space:** O(1).

## Edge Cases

- Empty list or one node.
- `k == 0` or `k` a multiple of `n`: list unchanged (return before making the ring).
- `k` larger than `n` (e.g. `2 * 10^9`): `k % n` is essential.

## Tips & Tricks

- Recognize "rotate list" -> **ring and cut**.
- Always do `k %= n`; without it you time out or walk forever.
- Remember the cut position: new tail at index `n - k - 1` (0-based).
- If you make the ring, make sure you always break it, or printing loops forever.

## Interview Follow-ups

- Rotate **left** by `k` (new tail at index `k - 1` after `k %= n`).
- Rotate an array by k (Arrays #11, reversal trick).
- Rotate a doubly linked list by k nodes.
