---
title: "Implement stack using queues"
number: 93
slug: 093-implement-stack-using-queues
level: Basic
difficulty: Easy
patterns: [stack, queue, design]
link: https://leetcode.com/problems/implement-stack-using-queues/
---

## Problem

Implement a LIFO stack using only standard queue operations (`push` to the back, `pop`/`front`
from the front, `size`, `empty`). Support `push(x)`, `pop()`, `top()` and `empty()`.

## Example

```text
push(1), push(2), push(3)
top()   -> 3
pop()   -> 3
pop()   -> 2
empty() -> false
```

## Approach

A queue hands out the *oldest* element, but a stack needs the *newest*. So we pay at insertion
time: after adding `x`, rotate all older elements behind it. That puts `x` at the front, and the
queue front is always the stack top.

Alternative (two queues, costly pop): push in O(1), and on pop move n-1 elements to a helper queue,
which makes pop O(n). Pick whichever operation is expected to be rarer and make it the costly one.

1. `push(x)`: `q.push(x)`, then repeat `size - 1` times: `q.push(q.front()); q.pop();`.
2. `pop()`: return and remove `q.front()`.
3. `top()`: return `q.front()`.
4. `empty()`: `q.empty()`.

## Dry Run

| op | queue after (front → back) | returns |
|---|---|---|
| push(1) | [1] | |
| push(2) | [2, 1] (pushed 2, rotated 1 behind it) | |
| push(3) | [3, 2, 1] (rotated 2 then 1) | |
| top() | [3, 2, 1] | 3 |
| pop() | [2, 1] | 3 |
| pop() | [1] | 2 |

## Complexity

- **Time:** push O(n), because it rotates n-1 elements. pop/top/empty are O(1).
- **Space:** O(n), one queue holding all elements.

## Edge Cases

- `pop`/`top` on an empty stack (LeetCode guarantees valid calls, so mention it anyway).
- The first push rotates 0 times.
- Many pushes followed by many pops: every push pays O(n).

## Tips & Tricks

- Key idea: one operation must be O(n). Decide which one and say why.
- The loop runs `size - 1` times, *after* pushing. Rotating `size` times puts x back at the end.
- Compare with #94 (queue from stacks), which achieves *amortized* O(1). Here it is not possible
  because rotating a queue does not reverse the order the way pouring a stack does.
- In C++ `queue::pop()` returns `void`, so read `front()` first.

## Interview Follow-ups

- Do it with two queues instead of one, with an O(1) push and O(n) pop.
- Implement a stack using a single deque or a priority queue (timestamps as priority).
- Why can't we get amortized O(1) for both operations as in #94?
