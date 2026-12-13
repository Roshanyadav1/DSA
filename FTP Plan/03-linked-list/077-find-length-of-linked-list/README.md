---
title: "Find length of linked list"
number: 77
slug: 077-find-length-of-linked-list
level: Basic
difficulty: Easy
patterns: [linked-list, traversal, recursion]
link: https://www.geeksforgeeks.org/problems/count-nodes-of-linked-list/1
---

## Problem

Given the `head` of a singly linked list, return the number of nodes in it. Implement it both iteratively and recursively.

- **Input:** `head` (possibly `nullptr`)
- **Output:** integer length

## Example

```text
Input:  1 -> 2 -> 3 -> 4 -> 5
Output: 5

Input:  (empty)
Output: 0
```

## Approach

**Intuition:** a linked list has no stored size and no random access. The only way to know how many nodes there are is to walk from the head until `next` is `nullptr`, counting as you go.

Iterative:
1. `count = 0`, `cur = head`.
2. While `cur`: `count++`, `cur = cur->next`.
3. Return `count`.

Recursive (definition-based):
1. If `head == nullptr` return 0.
2. Return `1 + length(head->next)`.

## Dry Run

`1 -> 2 -> 3` (iterative):

| Step | cur | count |
|------|-----|-------|
| 0 | 1 | 0 |
| 1 | 2 | 1 |
| 2 | 3 | 2 |
| 3 | null | 3 -> return |

Recursive: `len(1) = 1 + len(2) = 1 + 1 + len(3) = 1 + 1 + 1 + len(null) = 3`.

## Complexity

- **Time:** O(n), each node is visited once.
- **Space:** O(1) iterative; O(n) recursive (one stack frame per node).

## Edge Cases

- Empty list -> 0.
- Single node -> 1.
- Cyclic list: the plain loop never ends. Detect the cycle first (#72) if that is possible.
- Very long list: recursion can overflow the stack; prefer iteration.

## Tips & Tricks

- This is the "hello world" of linked-list traversal; the loop `for (cur = head; cur; cur = cur->next)` appears in almost every problem.
- Many problems (rotate #81, intersection #78 brute force, remove n-th from end) begin with "compute the length".
- Off-by-one check: loop on `cur`, not `cur->next`, or you miss the last node.
- `std::list::size()` is O(1) in C++11+, but a hand-made list has no such field.

## Interview Follow-ups

- Length of a list that may contain a cycle (count nodes before the loop + loop length).
- Check if the length is even or odd in one pass without counting (move 2 steps at a time).
- Return the n-th node from the end without computing the length (#83).
