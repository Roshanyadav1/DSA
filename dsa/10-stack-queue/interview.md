---
title: Stack & Queue – Interview Questions
type: interview
---

## Conceptual Questions

### Q1. What is the difference between a stack and a queue?

A stack is **LIFO** — the last pushed element is removed first (think plates). A queue is
**FIFO** — the first inserted element is removed first (think a line). Stacks fit nested/undo
behaviour (recursion, brackets, DFS); queues fit arrival-order processing (BFS, schedulers).

### Q2. How would you implement a stack using an array, and what happens when it is full?

Keep an array `a` and an integer `top` (count of elements). `push(x)`: `a[top++] = x`;
`pop()`: `--top`; `peek()`: `a[top-1]`. If fixed-size, pushing when `top == capacity` is a
**stack overflow** — return an error or grow the array (double it, like `vector`), which keeps push
amortized O(1).

### Q3. Why does a circular queue use modulo arithmetic?

With a plain array, after many pops the front moves right and the space before it is wasted.
A circular queue wraps indices: `tail = (tail + 1) % cap`. This reuses freed slots, giving O(1)
push/pop without shifting. To distinguish full vs empty, keep a `size` counter (or leave one slot empty).

### Q4. What is a monotonic stack and why is it O(n)?

A stack whose elements stay sorted (increasing or decreasing). Before pushing `x`, we pop
everything that breaks the order; each popped element has found its "next greater/smaller".
Although there is a nested `while`, **each element is pushed once and popped at most once**,
so total work is at most 2n operations → O(n).

### Q5. How do you implement a queue using two stacks? What is the complexity?

Use `in` for pushes and `out` for pops. On pop/peek, if `out` is empty, move all of `in` into
`out` (reversing the order so the oldest is on top). Each element moves from `in` to `out` exactly
once, so pops are **amortized O(1)** even though one particular pop can be O(n).

### Q6. How do you implement a stack using queues?

One-queue method: on `push(x)`, enqueue `x` and then rotate the previous `size-1` elements to the
back (`q.push(q.front()); q.pop();`). Now `x` is at the front, so pop/top are O(1) and push is O(n).

### Q7. How would you design a stack that returns the minimum in O(1)?

Store pairs `(value, minSoFar)` — the minimum of this element and everything below it. `getMin()`
is `top().second`. Alternative with less memory: a second stack that only pushes when the new
value is `<=` the current min.

### Q8. What is a deque and when would you prefer it over a stack or queue?

A double-ended queue with O(1) insert/delete at both ends (and O(1) random access in C++). Use it
for **sliding window max/min** (monotonic deque), 0-1 BFS (push weight-0 edges to the front), or
when you need both stack and queue behaviour.

### Q9. Where is the stack used inside a running program?

The **call stack** stores a frame per active function call (return address, parameters, locals).
Deep recursion can overflow it — that's why iterative DFS with an explicit `stack` is sometimes
required for very deep trees/graphs (e.g., 10^5+ depth).

### Q10. How do you evaluate a postfix (Reverse Polish) expression?

Scan tokens left to right. Numbers are pushed; on an operator pop `b` then `a` and push `a op b`.
The final stack top is the answer. Order matters for `-` and `/`.

```text
"2 1 + 3 *" -> push 2, push 1, '+' -> 3, push 3, '*' -> 9
```

### Q11. What is the difference between `std::queue` and `std::priority_queue`?

`queue` is FIFO. `priority_queue` is a **binary heap**: `top()` is always the largest element
(max-heap by default), push/pop are O(log n). Despite the name it is not a FIFO structure.

### Q12. How do you find the previous smaller element for every index?

Iterate left to right with a stack of indices. Pop while `a[top] >= a[i]`; after popping, the top
(if any) is the previous smaller element of `i`; then push `i`. O(n) — the building block for
Largest Rectangle in Histogram and Sum of Subarray Minimums.

## Coding Questions Asked Frequently

| Problem | Companies | Key idea |
|---|---|---|
| Valid Parentheses | Amazon, Google, Meta, Microsoft | Stack of openers; match on closers |
| Min Stack | Amazon, Bloomberg, Microsoft | Store min-so-far with each element |
| Daily Temperatures | Amazon, Meta, Google | Monotonic decreasing stack of indices |
| Next Greater Element I/II | Amazon, Microsoft, Flipkart | Monotonic stack; circular = 2n loop |
| Implement Queue using Stacks | Microsoft, Amazon, Apple | Lazy transfer between two stacks |
| Largest Rectangle in Histogram | Google, Amazon, Microsoft | Increasing stack, compute width on pop |
| Sliding Window Maximum | Amazon, Google, Uber | Monotonic deque of indices |
| Evaluate Reverse Polish Notation | LinkedIn, Amazon | Operand stack |
| Decode String | Google, Amazon, Bloomberg | Count stack + string stack |
| Asteroid Collision | Amazon, Uber, Lyft | Stack simulation of collisions |

## How to Talk Through It

- **Name the clue out loud**: "Closing brackets must match the *most recent* opener — that's LIFO,
  so a stack." or "For each element I need the *next greater* one — that's a monotonic stack."
- **Start with brute force**: for next-greater problems state the O(n^2) double loop first, then
  say "the inner loop re-scans elements; a stack lets me remember only the candidates that can
  still be an answer."
- **Say what the stack stores and its invariant**: "The stack holds indices whose answer is not yet
  known, with temperatures strictly decreasing from bottom to top."
- **Justify the complexity** with the amortized argument: each index is pushed and popped once.
- **Trace a tiny example** (3-5 elements) showing the stack after each step — interviewers love
  seeing the state evolve.
- **Call out edge cases**: empty input, all-equal elements (strict vs non-strict comparison),
  leftover elements in the stack, popping from an empty stack.
- For design questions (Min Stack, Queue via Stacks) state the **API contract first**, then the
  invariant, then each method's complexity.
