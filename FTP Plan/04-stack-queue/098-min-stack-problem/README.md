---
title: "Min stack problem"
number: 98
slug: 098-min-stack-problem
level: Intermediate
related: dsa/10-stack-queue/problems/04-min-stack
difficulty: Medium
patterns: [stack, design]
link: https://leetcode.com/problems/min-stack/
---

> 📖 Full deep-dive with more approaches: [Min Stack](../../../dsa/10-stack-queue/problems/04-min-stack/)

## Problem

Design a stack that supports `push(val)`, `pop()`, `top()` and `getMin()` (the minimum element
currently in the stack). **Every** operation must be O(1).

## Example

```text
push(-2), push(0), push(-3)
getMin() -> -3
pop()
top()    -> 0
getMin() -> -2
```

## Approach

A single `curMin` variable breaks when you pop the minimum, because you would need to rescan to find
the previous one. Key observation: a stack only changes at the top, so "the minimum of this
element and everything below it" never changes while the element is on the stack. Store it next
to each element at push time.

Brute force: scan the whole stack inside `getMin()`. That is O(n).

1. `push(x)`: `m = empty ? x : min(x, top.min)`, then push `(x, m)`.
2. `pop()`: pop the pair. The previous minimum is automatically exposed.
3. `top()`: `top.value`. `getMin()`: `top.min`.

Space-saving variant: a second stack `mins` that pushes only when `x <= mins.top()`, and pops when
the popped value equals `mins.top()`. Use `<=` so duplicate minimums survive.

## Dry Run

| op | stack (bottom→top, value/min) | returns |
|---|---|---|
| push(-2) | (-2/-2) | |
| push(0) | (-2/-2) (0/-2) | |
| push(-3) | (-2/-2) (0/-2) (-3/-3) | |
| getMin() | unchanged | -3 |
| pop() | (-2/-2) (0/-2) | |
| top() | unchanged | 0 |
| getMin() | unchanged | -2 |

## Complexity

- **Time:** O(1) for every operation, because each one is one stack access.
- **Space:** O(n), with an extra `int` per element (the two-stack variant uses less when mins are rare).

## Edge Cases

- Duplicate minimums (push 5, push 5, pop → min is still 5).
- Negative values and `INT_MIN`/`INT_MAX`.
- Calls on an empty stack (LeetCode guarantees they don't happen, but mention it).

## Tips & Tricks

- "O(1) min/max on a changing stack" means caching the aggregate **per level**.
- In the two-stack variant, using `<` instead of `<=` is the classic bug (duplicates break it).
- The same trick works for max, sum, gcd, or any aggregate that only depends on the elements below.
- Bonus O(1)-extra-space trick: store the encoded value `2*x - min` when `x < min` (watch for overflow, use `long long`).

## Interview Follow-ups

- Max stack with `popMax()` (LeetCode 716): needs a balanced BST or heap with lazy deletion.
- Min queue: build it from two min stacks (the #94 idea + this one).
- O(1) extra space version (encoded values).
