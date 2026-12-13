---
title: Implement Queue using Stacks
slug: implement-queue-using-stacks
difficulty: Easy
order: 3
patterns: [stack, queue, design, amortized-analysis]
companies: [Microsoft, Amazon, Apple, Bloomberg]
leetcode: https://leetcode.com/problems/implement-queue-using-stacks/
---

## Problem

Implement a FIFO queue using **only two stacks** (only `push`, `pop`, `top/peek`, `size`, `empty`
are allowed on them). Support:

- `push(x)` – add `x` to the back of the queue.
- `pop()` – remove and return the front element.
- `peek()` – return the front element.
- `empty()` – return whether the queue is empty.

## Examples

```text
Input:
  ["MyQueue","push","push","peek","pop","empty"]
  [[],[1],[2],[],[],[]]
Output:
  [null,null,null,1,1,false]
Explanation: queue is [1,2]; peek -> 1; pop -> 1 leaves [2]; not empty.
```

```text
Input:  push 1, push 2, pop, push 3, pop, pop, empty
Output: 1, 2, 3, true
Explanation: Interleaving pushes and pops must still preserve arrival order.
```

## Constraints

- `1 <= x <= 9`
- At most 100 calls in total.
- `pop` and `peek` are always valid (queue is non-empty).
- Follow-up: every operation should be **amortized O(1)**.

## Intuition

A stack reverses order. Reverse twice and you are back to the original order! So:

- `in` stack receives all pushes (newest on top).
- `out` stack serves pops/peeks (oldest on top).
- When `out` is empty and we need the front, pour **all** of `in` into `out` — that reverses
  them so the oldest element ends up on top of `out`.

```text
push 1,2,3:        in: [1 2 3]  out: []
pop():  out empty -> pour         in: []        out: [3 2 1]  -> pop 1
push 4:            in: [4]       out: [3 2]
pop():  out not empty            -> pop 2   (4 stays in 'in' until out runs dry)
```

The crucial rule: **never pour while `out` still has elements**, or you would bury older
elements under newer ones.

## Approach 1: Brute Force

Keep everything in one stack `s`. To pop the bottom (oldest) element, move all elements to a
temporary stack, pop the last one, then move everything back.

- push O(1), **pop/peek O(n)** every time. Space O(n).

## Approach 2: Optimal

1. `push(x)`: `in.push(x)`.
2. `peek()`: if `out` is empty, move every element from `in` to `out`. Return `out.top()`.
3. `pop()`: call `peek()` to make sure `out` is filled, then pop and return `out.top()`.
4. `empty()`: return `in.empty() && out.empty()`.

## Dry Run

Second example: push 1, push 2, pop, push 3, pop, pop

| op | in (bottom→top) | out (bottom→top) | returned |
|---|---|---|---|
| push 1 | 1 | — | |
| push 2 | 1 2 | — | |
| pop | — | 2 1 → pop 1 → 2 | **1** |
| push 3 | 3 | 2 | |
| pop | 3 | — | **2** |
| pop | — | 3 → pop → — | **3** |
| empty | — | — | **true** |

## Complexity

- **push: O(1)**.
- **pop / peek: amortized O(1)** — each element is moved from `in` to `out` exactly once in its
  lifetime and popped once, so n operations do O(n) total work. A single pop can be O(n) when a
  transfer happens.
- **Space: O(n)** for the elements.

## Edge Cases

- Interleaved push/pop (example 2) — the "pour only when out is empty" rule keeps order correct.
- `peek` called twice in a row must not transfer twice (it won't — `out` is non-empty).
- `empty()` must check **both** stacks.

## Follow-ups & Interview Tips

- Explain **amortized** analysis with the "each element pays for 2 pushes and 2 pops" accounting.
- Reverse problem: **Stack using Queues** — push O(n) by rotating, or pop O(n).
- Real-world: this is how some functional languages build immutable queues (two lists).
- Ask: "Is a single operation allowed to be O(n), as long as the average is O(1)?"

## Related Problems

- [Implement Stack using Queues](https://leetcode.com/problems/implement-stack-using-queues/)
- [Min Stack](https://leetcode.com/problems/min-stack/)
- [Design Circular Queue](https://leetcode.com/problems/design-circular-queue/)
- [GFG – Queue using two Stacks](https://www.geeksforgeeks.org/problems/queue-using-two-stacks/1)
