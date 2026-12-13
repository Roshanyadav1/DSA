---
title: "Remove N-th node from end"
number: 83
slug: 083-remove-n-th-node-from-end
level: Intermediate
related: dsa/09-linked-list/problems/05-remove-nth-node-from-end
difficulty: Medium
patterns: [two-pointers, dummy-node, linked-list]
link: https://leetcode.com/problems/remove-nth-node-from-end-of-list/
---

> 📖 Full deep-dive with more approaches: [Remove Nth Node From End of List](../../../dsa/09-linked-list/problems/05-remove-nth-node-from-end/)

## Problem

Given the `head` of a linked list, remove the `n`-th node from the **end** and return the head. `1 <= n <= length`.

- **Input:** `head`, `n`
- **Output:** head of the modified list

## Example

```text
Input:  1 -> 2 -> 3 -> 4 -> 5,  n = 2
Output: 1 -> 2 -> 3 -> 5

Input:  1,  n = 1
Output: (empty)
```

## Approach

**Intuition:** keep two pointers exactly `n + 1` nodes apart. When the front one falls off the end, the back one is sitting **just before** the node to delete. A dummy node in front of the head makes "delete the head" work like any other case.

Brute force (two passes): compute length `L`, then delete the node at index `L - n` from the front. O(L) time, O(1) space.

Optimal (one pass):
1. `dummy.next = head`; `fast = slow = &dummy`.
2. Move `fast` forward `n + 1` times.
3. Move both until `fast == nullptr`.
4. `slow->next = slow->next->next` (delete the skipped node).
5. Return `dummy.next`.

## Dry Run

`1 2 3 4 5`, n = 2 (D = dummy):

| Step | slow | fast |
|------|------|------|
| after gap (3 moves) | D | 3 |
| move | 1 | 4 |
| move | 2 | 5 |
| move | 3 | null -> stop |

`slow = 3`, delete `4` -> `1 2 3 5`.

## Complexity

- **Time:** O(L), a single pass.
- **Space:** O(1).

## Edge Cases

- `n == length`: remove the head (dummy handles it).
- Single-node list: result is empty.
- `n == 1`: remove the tail.

## Tips & Tricks

- "k-th from the end in one pass" -> **fixed gap two pointers**.
- Gap of `n + 1` from the dummy (not `n`) so `slow` stops *before* the target.
- Always use a dummy when the head itself might be removed.
- `delete` the removed node in C++.

## Interview Follow-ups

- Return the k-th node from the end without deleting (same gap, gap = k).
- Swap the k-th node from the start with the k-th from the end (LeetCode 1721).
- What if `n` may exceed the length? Check `fast` for null during the gap step.
