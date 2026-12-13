---
title: "Design stack with O(1) middle element retrieval"
number: 110
slug: 110-design-stack-with-o-middle-element-retrieval
level: Advanced
difficulty: Medium
patterns: [stack, design, linked-list]
link: https://www.geeksforgeeks.org/design-a-stack-with-find-middle-operation/
---

## Problem

Design a stack that supports, **each in O(1)**:

- `push(x)`, `pop()`
- `findMiddle()`: return the middle element
- `deleteMiddle()`: remove and return the middle element

For `n` elements, the middle is the element at 1-based position `(n+1)/2` counted from the
**bottom** (the lower middle when n is even).

## Example

```text
push 11, 22, 33, 44, 55, 66, 77
findMiddle()   -> 44
pop()          -> 77      findMiddle() -> 33
pop()          -> 66      findMiddle() -> 33
deleteMiddle() -> 33      stack: 11 22 44 55
findMiddle()   -> 22
```

## Approach

An array cannot delete from the middle in O(1). A singly linked list cannot move a middle pointer
**backwards**. A **doubly linked list** can do both: keep `top`, a `mid` pointer and the size `n`.
Each operation changes `n` by one, so the middle shifts by at most one node, and parity tells us
which way.

Brute force: walk n/2 nodes on every `findMiddle`. That is O(n).

With `n` = the size **before** the operation:

1. `push`: add the node on top. If `n == 0`, `mid = node`. Else if `n` is even, `mid = mid->up`.
2. `pop`: if `n == 1`, `mid = null`. Else if `n` is odd, `mid = mid->down`. Then unlink the top.
3. `deleteMiddle`: the new mid is `mid->down` if `n` is odd, else `mid->up`. Unlink the old mid (it may be the top).
4. `findMiddle`: `mid->val`.

Why parity: the middle position `(n+1)/2` grows by one on the push from n to n+1 only when n is even,
and shrinks by one on the pop from n to n-1 only when n is odd.

## Dry Run

| op | n after | stack (bottom→top) | mid |
|---|---|---|---|
| push 11..77 | 7 | 11 22 33 44 55 66 77 | 44 (pos 4) |
| pop() | 6 | 11 22 33 44 55 66 | n was 7 (odd) → 33 |
| pop() | 5 | 11 22 33 44 55 | n was 6 (even) → stays 33 |
| deleteMiddle() | 4 | 11 22 44 55 | n was 5 (odd) → down = 22 |
| pop() | 3 | 11 22 44 | n was 4 (even) → stays 22 |

## Complexity

- **Time:** O(1) for every operation, with a constant number of pointer updates.
- **Space:** O(n) for the nodes (two pointers each).

## Edge Cases

- Operations on an empty stack → return `-1`.
- `n = 1`: the middle is the top, and pop/deleteMiddle must set `mid = null`.
- `n = 2` and deleteMiddle: the bottom is the middle, and the new mid is the top.
- The middle is the top node itself: update `top` when unlinking.

## Tips & Tricks

- "O(1) access to the middle of a changing sequence" means a doubly linked list plus a mid pointer that moves by parity.
- Decide on the even-n convention (lower or upper middle) up front and derive the parity rules from it.
- Draw n = 1, 2, 3 by hand. Every off-by-one bug shows up there.
- Free nodes in a destructor to avoid leaks (or use `std::list` with an iterator as `mid`).

## Interview Follow-ups

- Also support `getMin()` in O(1) (combine with #98).
- Support `pushMiddle`/`popMiddle` on a queue (LeetCode 1670): two deques kept balanced.
- Reverse the stack, or delete the k-th element, efficiently.
- Implement it with `std::list` and an iterator instead of raw pointers.
