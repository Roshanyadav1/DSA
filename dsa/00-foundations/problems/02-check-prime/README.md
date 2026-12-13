---
title: Check Prime
slug: check-prime
difficulty: Easy
order: 2
patterns: [math, sqrt-decomposition]
companies: [Amazon, TCS, Wipro, Cognizant]
leetcode: https://www.geeksforgeeks.org/problems/prime-number2314/1
---

## Problem

Given a positive integer `n`, decide whether it is **prime** — greater than 1 and divisible only
by 1 and itself.

## Examples

```text
Input:  n = 29
Output: true
Explanation: no number in 2..28 divides 29.
```

```text
Input:  n = 36
Output: false
Explanation: 36 = 2 * 18 (also 3*12, 4*9, 6*6).
```

```text
Input:  n = 1
Output: false
Explanation: 1 is neither prime nor composite by definition.
```

## Constraints

- `1 ≤ n ≤ 10⁹` (so O(n) = 10⁹ is too slow, O(√n) ≈ 31 623 is instant).

## Intuition

Divisors come in **pairs**: if `a * b = n` with `a ≤ b`, then `a ≤ √n`.

```
n = 36
  1 x 36
  2 x 18
  3 x 12
  4 x  9
  6 x  6   <- sqrt(36) = 6 : the pairs "mirror" after this point
  9 x  4
 ...
```

So if no number in `2..√n` divides `n`, nothing above √n can either (its partner would be
below √n). The constraint `n ≤ 10⁹` is the hint that O(n) is too slow and O(√n) is expected.

## Approach 1: Brute Force

Try every `d` from 2 to `n - 1`; if any divides `n`, it is not prime. **O(n)** time — 10⁹
operations in the worst case, too slow.

## Approach 2: Optimal

1. If `n < 2` → false. If `n < 4` → true (2 and 3).
2. If `n` is divisible by 2 or 3 → false.
3. Every prime > 3 has the form `6k ± 1`, so test `i = 5, 7, 11, 13, 17, 19, …`:
   loop `i` from 5 while `i * i ≤ n`, step 6, checking `i` and `i + 2`.
4. If nothing divides → true.

Use `i * i <= n` (with `long long`) instead of `i <= sqrt(n)` to avoid floating-point errors.
A simpler version (loop every `i` from 2 while `i * i ≤ n`) is also O(√n) and fine in interviews.

## Dry Run

`n = 29`

| Step | check | i | i·i ≤ 29? | 29 % i | 29 % (i+2) | result |
|---|---|---|---|---|---|---|
| 1 | n < 2? | — | — | — | — | no |
| 2 | n < 4? | — | — | — | — | no |
| 3 | %2, %3 | — | — | 1, 2 | — | not divisible |
| 4 | loop | 5 | 25 ≤ 29 ✓ | 4 | 29 % 7 = 1 | continue |
| 5 | loop | 11 | 121 ≤ 29 ✗ | — | — | exit loop |
| 6 | return | — | — | — | — | **true** |

## Complexity

- **Time:** O(√n) — at most √n / 3 loop iterations.
- **Space:** O(1).

## Edge Cases

- `n = 1` → false; `n = 2`, `n = 3` → true.
- Perfect squares of primes (`49 = 7·7`) — the `<=` in `i * i <= n` is essential.
- Large `n` near `INT_MAX` → `i * i` overflows `int`; use `long long`.

## Follow-ups & Interview Tips

- **Many queries / all primes up to N?** Use the **Sieve of Eratosthenes** — O(N log log N) once,
  then O(1) per query (see "Count Primes").
- **Prime factorisation** uses the same √n loop: divide out each factor while it divides.
- For `n` up to 10¹⁸, mention **Miller–Rabin** (probabilistic, O(k log³ n)).

## Related Problems

- [Count Primes](https://leetcode.com/problems/count-primes/)
- [All Divisors of a Number (GFG)](https://www.geeksforgeeks.org/problems/all-divisors-of-a-number/1)
- [Ugly Number](https://leetcode.com/problems/ugly-number/)
- [GCD (Euclid)](../03-gcd-euclid/)
