---
title: "Implement queue using stacks"
number: 94
slug: 094-implement-queue-using-stacks
level: Basic
related: dsa/10-stack-queue/problems/03-implement-queue-using-stacks
difficulty: Easy
patterns: [stack, queue, amortized-analysis]
link: https://leetcode.com/problems/implement-queue-using-stacks/
---

> 📖 Full deep-dive with more approaches: [Implement Queue using Stacks](../../../dsa/10-stack-queue/problems/03-implement-queue-using-stacks/)

## Problem

Implement a FIFO queue using only two stacks (push/pop/top/size/empty). Support `push(x)`,
`pop()`, `peek()` and `empty()`. The goal is amortized O(1) per operation.

## Example

```text
push(1), push(2)
peek()  -> 1
pop()   -> 1
empty() -> false
push(3)
pop()   -> 2
pop()   -> 3
```

## Approach

Pouring one stack into another **reverses** it, and reversing LIFO order gives FIFO order. So keep
an `in` stack for pushes and an `out` stack for pops. Refill `out` only when it is empty, so every
element is moved at most once.

Brute force: move everything to a helper stack on *every* push to keep the oldest on top. That is O(n) per push.

1. `push(x)`: `in.push(x)`.
2. `peek()`/`pop()`: if `out` is empty, pop everything from `in` and push it onto `out`. Then use `out.top()`.
3. `empty()`: both stacks are empty.

## Dry Run

| op | in (bottom→top) | out (bottom→top) | returns |
|---|---|---|---|
| push(1) | [1] | [] | |
| push(2) | [1, 2] | [] | |
| peek() | [] | [2, 1] (transferred) | 1 |
| pop() | [] | [2] | 1 |
| push(3) | [3] | [2] | |
| pop() | [3] | [] | 2 (no transfer, out not empty) |
| pop() | [] | [] | 3 (transfer 3, then pop) |

## Complexity

- **Time:** push O(1). pop/peek are amortized O(1), because each element is pushed and popped at most twice in total.
  A single pop can cost O(n) in the worst case.
- **Space:** O(n) across the two stacks.

## Edge Cases

- Interleaved push/pop: never transfer while `out` still has elements, or the order breaks.
- `pop`/`peek` on an empty queue.
- A single element works fine.

## Tips & Tricks

- Mnemonic: "**in** for writes, **out** for reads, pour only when out is dry."
- The classic bug is transferring on every pop even when `out` is non-empty.
- Be ready to explain amortized analysis: total work over n operations is O(n).
- Refactor the transfer into a helper so `pop` and `peek` share it.

## Interview Follow-ups

- Implement a stack using queues (#93). Why is there no amortized trick there?
- Make the worst case O(1) per operation as well (real-time queue / incremental transfer).
- Implement a queue with a single stack plus recursion (the call stack acts as the second stack).
