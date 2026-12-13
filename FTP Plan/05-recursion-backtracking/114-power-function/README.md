---
title: "Power function (x^n)"
number: 114
slug: 114-power-function
level: Basic
difficulty: Medium
patterns: [recursion, divide-and-conquer, fast-exponentiation]
link: https://leetcode.com/problems/powx-n/
---

## Problem

Implement `pow(x, n)`: return `x` raised to the integer power `n`.

- **Input:** a double `x` and an integer `n` (`-2^31 ≤ n ≤ 2^31 - 1`, may be negative).
- **Output:** `x^n` as a double.

## Example

```text
Input:  x = 2.0, n = 10
Output: 1024.0

Input:  x = 2.0, n = -2
Output: 0.25      (2^-2 = 1/4)
```

## Approach

**Intuition:** multiplying `x` by itself `n` times is wasteful. Since `x^n = (x^(n/2))^2`, one
recursive call on **half** the exponent plus one squaring is enough; if `n` is odd, multiply by one
extra `x`. Halving the exponent each call gives `log n` levels.

Brute force: loop `n` times, `O(n)`, too slow for `n ≈ 2^31`.

1. Convert `n` to `long long N` (so `-INT_MIN` does not overflow). If `N < 0`, set `x = 1/x`, `N = -N`.
2. `fastPow(x, N)`: if `N == 0` return `1`.
3. `half = fastPow(x, N / 2)` (computed **once**).
4. Return `half * half` if `N` is even, else `half * half * x`.

## Dry Run

`x = 2, n = 10`

| N | half = pow(N/2) | N odd? | returns |
|---|-----------------|--------|---------|
| 10 | pow(5) = 32 | no | 32 × 32 = 1024 |
| 5 | pow(2) = 4 | yes | 4 × 4 × 2 = 32 |
| 2 | pow(1) = 2 | no | 2 × 2 = 4 |
| 1 | pow(0) = 1 | yes | 1 × 1 × 2 = 2 |
| 0 | - | - | 1 (base) |

## Complexity

- **Time:** `O(log n)`, the exponent halves each call.
- **Space:** `O(log n)` recursion stack (`O(1)` with the iterative bit-by-bit version).

## Edge Cases

- `n = 0` → `1` (even for `x = 0`, by convention).
- `n = INT_MIN`: negating an `int` overflows; use `long long`.
- `x = 0` with negative `n` → division by zero (infinity).
- `x = 1` or `x = -1` with huge `n`.

## Tips & Tricks

- Recognize it: "compute something to a huge power" → binary exponentiation.
- Common mistake: writing `pow(x, n/2) * pow(x, n/2)`; two calls bring it back to `O(n)`.
- Same idea with `% mod` after each multiplication gives modular exponentiation (`a^b mod m`).
- Iterative form: while `N > 0`, if `N & 1` multiply result by `x`; square `x`; shift `N`.

## Interview Follow-ups

- Modular exponentiation `a^b mod m` (used in hashing, modular inverse via Fermat).
- Matrix exponentiation to get the N-th Fibonacci number in `O(log n)`.
- Super Pow (LeetCode 372): exponent given as an array of digits.
