---
title: "Delete node without head pointer"
number: 76
slug: 076-delete-node-without-head-pointer
level: Basic
difficulty: Medium
patterns: [linked-list, value-copy]
link: https://leetcode.com/problems/delete-node-in-a-linked-list/
---

## Problem

You are given a pointer to a node **inside** a singly linked list, but **not** the head. Delete that node from the list. The node is guaranteed not to be the tail, and values are unique.

- **Input:** `node` (a pointer to the node to delete)
- **Output:** nothing; the list must now read as if that value was removed

## Example

```text
List:   4 -> 5 -> 1 -> 9,   node = (the node with value 5)
Result: 4 -> 1 -> 9

List:   4 -> 5 -> 1 -> 9,   node = (the node with value 1)
Result: 4 -> 5 -> 9
```

## Approach

**Intuition:** normally we delete a node by changing its *predecessor's* `next`. Without the head we cannot reach the predecessor. But we can reach the **successor**. So make the current node *become* its successor (copy the value), then delete the successor, which we *can* unlink because we hold the node before it.

There is no other brute force: walking backwards is impossible in a singly linked list.

Steps:
1. `victim = node->next`.
2. `node->val = victim->val`.
3. `node->next = victim->next`.
4. `delete victim`.

## Dry Run

`4 -> 5 -> 1 -> 9`, node = 5:

| Step | node->val | node->next | list |
|------|-----------|------------|------|
| start | 5 | 1 | 4 5 1 9 |
| copy | 1 | 1 (victim) | 4 1 1 9 |
| relink | 1 | 9 | 4 1 9 |
| delete victim | - | - | 4 1 9 |

## Complexity

- **Time:** O(1), a constant number of pointer operations.
- **Space:** O(1).

## Edge Cases

- Node is the tail: **cannot** be done this way (there is no successor to copy from). Mention this to the interviewer; the best you can do is mark it as a sentinel value.
- Node is the head: works fine.
- Two-node list, deleting the first: copies the second's value and becomes the single node.

## Tips & Tricks

- Recognize it from "you are not given the head" / "only access to that node".
- Remember the phrase: **"copy the next one, delete the next one"**.
- Technically the *node object* that disappears is the successor; any external pointer to the successor now dangles. Worth mentioning in an interview.
- For a node with large satellite data, copying the value may be expensive; swapping pointers to the data is the fix.

## Interview Follow-ups

- Why can't you delete the tail this way? (No successor; predecessor unreachable.)
- Delete a node given only its pointer in a **doubly** linked list (easy: use `prev`).
- What breaks if other code holds pointers to the successor node?
