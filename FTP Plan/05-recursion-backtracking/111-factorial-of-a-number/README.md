---
title: "Factorial of a number"
number: 111
slug: 111-factorial-of-a-number
level: Basic
difficulty: Easy
patterns: [recursion, math]
link: https://www.geeksforgeeks.org/problems/factorial5739/1
---

## Problem

Given a non-negative integer `n`, return `n!` = `1 × 2 × … × n`, with `0! = 1`.

- **Input:** an integer `n` (`0 ≤ n ≤ 20`, so the answer fits in `long long`).
- **Output:** the value of `n!`.

## Example

```text
Input:  n = 5
Output: 120
Explanation: 5! = 5 × 4 × 3 × 2 × 1 = 120

Input:  n = 0
Output: 1
```

## Approach

**Intuition:** the factorial is defined *in terms of itself*: `n! = n × (n-1)!`. That is exactly
the shape of a recursive function: solve a smaller copy of the problem, then do one step of work.
Every recursion needs a **base case** that stops it: here `0! = 1`.

1. If `n <= 1`, return `1` (base case covers both `0!` and `1!`).
2. Otherwise return `n * factorial(n - 1)`.

The iterative version (multiply `1..n` in a loop) is equally fast and uses `O(1)` space; the
solution file shows both.

## Dry Run

`factorial(5)`: the calls go down, then the results multiply on the way back up.

| Call | Waits for | Returns |
|------|-----------|---------|
| f(5) | 5 × f(4) | 5 × 24 = 120 |
| f(4) | 4 × f(3) | 4 × 6 = 24 |
| f(3) | 3 × f(2) | 3 × 2 = 6 |
| f(2) | 2 × f(1) | 2 × 1 = 2 |
| f(1) | base case | 1 |

## Complexity

- **Time:** `O(n)`, one call (one multiplication) per value from `n` down to 1.
- **Space:** `O(n)` for the recursion stack (`O(1)` for the loop version).

## Edge Cases

- `n = 0` must return `1`, not `0`.
- `n > 20` overflows `long long`; use `__int128`, big-integer strings, or modulo arithmetic.
- Negative `n` is undefined; reject it or return an error value.

## Tips & Tricks

- Recognize it: "defined using the previous value" → recursion with one base case.
- Always write the base case **first**; a missing base case means infinite recursion and a stack overflow.
- `20! ≈ 2.4 × 10^18` is the largest factorial that fits in a signed 64-bit integer; memorize it.
- Use `long long` (not `int`) for the return type: `13!` already overflows a 32-bit int.

## Interview Follow-ups

- Compute `n! mod 1e9+7` for `n` up to `10^6` (iterate and take the modulo at every step).
- Count trailing zeros of `n!` (count factors of 5: `n/5 + n/25 + …`).
- Factorial of a large number such as `100!` (store digits in a vector and multiply like on paper).
- Convert the recursion to tail recursion and explain why C++ may or may not optimize it.
