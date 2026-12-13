---
title: "Odd-Even linked list"
number: 84
slug: 084-odd-even-linked-list
level: Intermediate
difficulty: Medium
patterns: [linked-list, list-partition]
link: https://leetcode.com/problems/odd-even-linked-list/
---

## Problem

Given the `head` of a singly linked list, group all nodes at **odd positions** (1st, 3rd, 5th, ...) first, followed by all nodes at **even positions**, keeping the relative order inside each group. Positions, not values, decide the group. Use O(1) extra space and O(n) time.

- **Input:** `head`
- **Output:** head of the reordered list

## Example

```text
Input:  1 -> 2 -> 3 -> 4 -> 5
Output: 1 -> 3 -> 5 -> 2 -> 4

Input:  2 -> 1 -> 3 -> 5 -> 6 -> 4 -> 7
Output: 2 -> 3 -> 6 -> 7 -> 1 -> 5 -> 4
```

## Approach

**Intuition:** odd and even nodes alternate. If we unzip the list into two chains (odd chain, even chain) by skipping every other node, and then hang the even chain off the end of the odd chain, we are done. Only pointers change, no new nodes.

Brute force: copy odd-position values then even-position values into a vector and write them back (or build two new lists). O(n) time, O(n) space.

Optimal:
1. If `head` is null, return it.
2. `odd = head`, `even = head->next`, `evenHead = even`.
3. While `even && even->next`:
   - `odd->next = even->next; odd = odd->next;`
   - `even->next = odd->next; even = even->next;`
4. `odd->next = evenHead`; return `head`.

## Dry Run

`1 2 3 4 5`:

| Iter | odd | even | odd chain | even chain |
|------|-----|------|-----------|------------|
| start | 1 | 2 | 1 | 2 |
| 1 | 3 | 4 | 1 3 | 2 4 |
| 2 | 5 | null | 1 3 5 | 2 4 |
| stitch | - | - | 1 3 5 2 4 | |

## Complexity

- **Time:** O(n), each node is visited once.
- **Space:** O(1), only four pointers.

## Edge Cases

- Empty list, one node, two nodes: unchanged.
- Odd length: loop ends because `even` becomes null.
- Even length: loop ends because `even->next` is null; `even->next` is already null, so the list terminates correctly.

## Tips & Tricks

- "Group by position" or "unzip a list" -> two running tails + remember the second head.
- Save `evenHead` before the loop; you lose it otherwise.
- Loop condition `even && even->next` covers both odd and even lengths.
- Same skeleton solves **Partition List** (LeetCode 86): two chains by value `< x` and `>= x`, then join (use two dummies there).

## Interview Follow-ups

- Group by **value** parity instead of position (two dummy-headed chains).
- Partition list around a value x (LeetCode 86).
- Segregate 0s, 1s and 2s in a linked list (three chains).
- Split a list into two alternating lists (return both heads).
