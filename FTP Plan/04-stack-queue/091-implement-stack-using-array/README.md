---
title: "Implement stack using array"
number: 91
slug: 091-implement-stack-using-array
level: Basic
difficulty: Easy
patterns: [stack, design]
link: https://www.geeksforgeeks.org/problems/implement-stack-using-array/1
---

## Problem

Implement a stack of integers on top of a plain fixed-size array. Support:

- `push(x)`: put `x` on top (report overflow when the array is full)
- `pop()`: remove and return the top element (return `-1` when empty)
- `top()`, `size()`, `isEmpty()`

Every operation must run in O(1).

## Example

```text
capacity = 3
push(10), push(20), push(30)
push(40)   -> false (overflow)
top()      -> 30
pop()      -> 30
size()     -> 2
isEmpty()  -> false
```

## Approach

A stack only ever touches one end. If that end is the *right* end of an array, adding and removing
never shifts other elements, so a single index `topIdx` is all the bookkeeping we need.

1. Allocate `arr[capacity]` and set `topIdx = -1` (empty).
2. `push(x)`: if `topIdx + 1 == capacity` it is an overflow; otherwise `arr[++topIdx] = x`.
3. `pop()`: if `topIdx == -1` it is an underflow; otherwise return `arr[topIdx--]`.
4. `top()` returns `arr[topIdx]`, `size()` returns `topIdx + 1`, `isEmpty()` checks `topIdx == -1`.

Popped values are not erased. They are just outside the live range `[0, topIdx]` and get overwritten later.

## Dry Run

| op | topIdx after | array (live part) | returns |
|---|---|---|---|
| push(10) | 0 | [10] | true |
| push(20) | 1 | [10, 20] | true |
| push(30) | 2 | [10, 20, 30] | true |
| push(40) | 2 | [10, 20, 30] | false (full) |
| top() | 2 | [10, 20, 30] | 30 |
| pop() | 1 | [10, 20] | 30 |
| size() | 1 | [10, 20] | 2 |

## Complexity

- **Time:** O(1) per operation, since each one does a fixed number of index operations.
- **Space:** O(capacity) for the array, allocated up front.

## Edge Cases

- Pop or top on an empty stack (underflow): return a sentinel or throw.
- Push on a full stack (overflow).
- Capacity 0: every push overflows.
- After popping to empty and pushing again, reuse starts from index 0.

## Tips & Tricks

- Remember `topIdx = -1` means empty, and `topIdx = cap - 1` means full.
- Pre-increment on push (`arr[++topIdx]`) and post-decrement on pop (`arr[topIdx--]`). Mixing these up is the most common off-by-one bug.
- Interviewers ask this to check that you handle overflow/underflow, so always mention both.
- If the capacity is unknown, use a dynamic array (`vector::push_back`) for amortized O(1) pushes.

## Interview Follow-ups

- Implement two stacks in one array (one grows from the left, the other from the right).
- Implement *k* stacks in one array efficiently (free list + `next[]` array).
- Make the stack growable: double the capacity when full and explain the amortized cost.
- Implement a stack using a linked list and compare the trade-offs.
