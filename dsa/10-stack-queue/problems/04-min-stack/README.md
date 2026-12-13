---
title: Min Stack
slug: min-stack
difficulty: Medium
order: 4
patterns: [stack, design]
companies: [Amazon, Bloomberg, Microsoft, Google, Goldman Sachs]
leetcode: https://leetcode.com/problems/min-stack/
---

## Problem

Design a stack that supports these operations, **each in O(1) time**:

- `push(val)` – push `val` onto the stack.
- `pop()` – remove the top element.
- `top()` – return the top element.
- `getMin()` – return the **minimum** element currently in the stack.

## Examples

```text
Input:
  ["MinStack","push","push","push","getMin","pop","top","getMin"]
  [[],[-2],[0],[-3],[],[],[],[]]
Output:
  [null,null,null,null,-3,null,0,-2]
Explanation:
  push -2, push 0, push -3  -> stack [-2, 0, -3], min = -3
  pop                       -> stack [-2, 0],     top = 0, min = -2
```

```text
Input:  push 5, push 5, push 7, getMin, pop, pop, getMin
Output: 5, 5
Explanation: Duplicated minimums must survive popping one copy.
```

## Constraints

- `-2^31 <= val <= 2^31 - 1`
- `pop`, `top`, `getMin` are always called on a non-empty stack.
- At most `3 * 10^4` calls in total.

## Intuition

A single variable `curMin` fails: after you pop the minimum, what was the *previous* minimum?
You would have to rescan → O(n).

Key observation: a stack only changes at the top. So the minimum of "this element and everything
below it" **never changes while the element is on the stack**. Save that number alongside each
element at push time, and the top's saved value is always the global min.

```text
push -2  ->  | -2 , min -2 |
push  0  ->  |  0 , min -2 |
push -3  ->  | -3 , min -3 |   <- top: getMin() = -3
pop      ->  top is now (0, -2) so getMin() = -2 instantly
```

## Approach 1: Brute Force

Use a normal stack and compute `getMin()` by scanning all elements.

- push/pop/top O(1), **getMin O(n)**. Space O(n). Fails the O(1) requirement.

## Approach 2: Optimal

Stack of pairs `(value, minSoFar)`.

1. `push(x)`: `m = empty ? x : min(x, top.minSoFar)`; push `(x, m)`.
2. `pop()`: pop the pair.
3. `top()`: return `top.value`.
4. `getMin()`: return `top.minSoFar`.

Space-saving variant: a second stack `mins` that only pushes when `x <= mins.top()` and pops when
the popped value equals `mins.top()`. Use `<=` (not `<`) so duplicate minimums are handled.

## Dry Run

Example 1:

| op | stack after (bottom→top, as value/min) | returned |
|---|---|---|
| push(-2) | (-2/-2) | — |
| push(0) | (-2/-2) (0/-2) | — |
| push(-3) | (-2/-2) (0/-2) (-3/-3) | — |
| getMin() | unchanged | **-3** |
| pop() | (-2/-2) (0/-2) | — |
| top() | unchanged | **0** |
| getMin() | unchanged | **-2** |

## Complexity

- **Time: O(1)** for every operation — only the top is touched.
- **Space: O(n)** — one extra int per element (or fewer with the two-stack variant).

## Edge Cases

- Duplicate minimums (`push 5, push 5, pop` → min still 5). The pair approach handles this for free.
- Negative numbers and `INT_MIN` / `INT_MAX` values — no arithmetic, so no overflow in the pair approach.
- Single element: push then getMin returns that element.

## Follow-ups & Interview Tips

- **O(1) extra space trick**: store `2*x - curMin` when `x < curMin` (an "encoded" value) and decode
  on pop. Mention it, but note it needs `long long` to avoid overflow.
- **Max Stack** (LC 716) with `popMax` needs a balanced BST / multiset + list for O(log n).
- **Min Queue**: implement with two min-stacks (queue-from-two-stacks idea).
- State the invariant clearly: "each node stores the min of the stack from the bottom up to itself."

## Related Problems

- [Max Stack](https://leetcode.com/problems/max-stack/)
- [Implement Queue using Stacks](https://leetcode.com/problems/implement-queue-using-stacks/)
- [Sliding Window Maximum](https://leetcode.com/problems/sliding-window-maximum/)
- [GFG – Special Stack (getMin in O(1))](https://www.geeksforgeeks.org/problems/special-stack/1)
