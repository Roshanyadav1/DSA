---
title: "Fibonacci sequence"
number: 112
slug: 112-fibonacci-sequence
level: Basic
related: dsa/00-foundations/problems/04-fibonacci-recursion
difficulty: Easy
patterns: [recursion, memoization]
link: https://leetcode.com/problems/fibonacci-number/
---

> 📖 Full deep-dive with more approaches: [Fibonacci Number (Recursion)](../../../dsa/00-foundations/problems/04-fibonacci-recursion/)

## Problem

`F(0) = 0`, `F(1) = 1`, and `F(n) = F(n-1) + F(n-2)` for `n > 1`. Given `n`, return `F(n)`
(and, as a warm-up, print the first `n` terms of the sequence).

## Example

```text
Input:  n = 7
Output: 13
Sequence: 0 1 1 2 3 5 8 13
```

## Approach

**Intuition:** the definition is already a recursion with two base cases. The plain version,
however, recomputes the same values again and again (`F(3)` is computed twice inside `F(5)`), which
makes it exponential. Caching each answer the first time it is computed (**memoization**) turns the
call tree into a chain.

Brute force: plain recursion `fib(n-1) + fib(n-2)`, `O(2^n)` time.

1. Keep a `memo` array filled with `-1`.
2. `fib(n)`: if `n < 2` return `n`; if `memo[n] != -1` return it.
3. Otherwise compute `fib(n-1) + fib(n-2)`, store it in `memo[n]`, and return it.

The bottom-up loop with two variables (`a, b → b, a+b`) gives `O(1)` space.

## Dry Run

Memoized `fib(5)`: each value is computed once, then read from the cache.

| n | memo hit? | value |
|---|-----------|-------|
| 1 | base | 1 |
| 0 | base | 0 |
| 2 | no | 1 |
| 3 | no (uses memo[2]) | 2 |
| 4 | no (uses memo[3]) | 3 |
| 5 | no (uses memo[4]) | 5 |

## Complexity

- **Time:** `O(n)`, every `F(k)` is computed once.
- **Space:** `O(n)` for the memo and the recursion stack (`O(1)` for the iterative version).

## Edge Cases

- `n = 0` → `0` and `n = 1` → `1`.
- `F(93)` overflows signed 64-bit; use modulo or big integers beyond that.
- Very large `n` (e.g. `10^18`) needs matrix exponentiation, `O(log n)`.

## Tips & Tricks

- Recognize it: a recurrence with **overlapping subproblems** → memoize.
- Draw the call tree for `fib(5)` once; seeing the repeated nodes makes memoization obvious.
- Common mistake: forgetting the `memo[n] = …` assignment, which silently keeps it exponential.
- Iterative form: `for i in 2..n: c = a + b; a = b; b = c;`.

## Interview Follow-ups

- Climbing stairs (1 or 2 steps) is Fibonacci in disguise.
- Compute `F(n) mod m` for `n` up to `10^18` with fast matrix power.
- Tribonacci / N-th term of a general linear recurrence (see #117).
