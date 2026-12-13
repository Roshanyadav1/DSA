---
title: Reverse Integer
slug: reverse-integer
difficulty: Medium
order: 5
patterns: [math, digit-extraction, overflow]
companies: [Amazon, Bloomberg, Apple, Adobe]
leetcode: https://leetcode.com/problems/reverse-integer/
---

## Problem

Given a signed 32-bit integer `x`, return `x` with its digits reversed. If the reversed value
falls outside the signed 32-bit range `[-2³¹, 2³¹ - 1]`, return `0`. You may **not** use 64-bit
integers (pretend the machine only has 32-bit storage).

## Examples

```text
Input:  x = 123
Output: 321
```

```text
Input:  x = -120
Output: -21
Explanation: reversed digits are 021 -> 21, sign is kept.
```

```text
Input:  x = 1534236469
Output: 0
Explanation: 9646324351 > 2147483647, so it overflows.
```

## Constraints

- `-2³¹ ≤ x ≤ 2³¹ - 1`

## Intuition

It is the digit-extraction loop from *Count Digits* with an accumulator:

```
pop:  digit = x % 10;  x /= 10;
push: rev = rev * 10 + digit;
```

The only real challenge is **overflow**: `rev * 10 + digit` may exceed `INT_MAX` *during* the
computation, which is undefined behaviour in C++. So we check **before** we push.

In C++, `%` and `/` truncate toward zero, so for negative `x` the digits come out negative
(`-123 % 10 == -3`) and the same loop works for both signs.

## Approach 1: Brute Force

Convert to string, reverse it, parse it back with `stoll` into a 64-bit integer and compare with
the 32-bit limits. O(log x) time, O(log x) space — but it violates the "no 64-bit" rule.

## Approach 2: Optimal

1. `rev = 0`.
2. While `x != 0`:
   1. `digit = x % 10`, `x /= 10`.
   2. If `rev > INT_MAX / 10` or (`rev == INT_MAX / 10` and `digit > 7`) → return 0.
   3. If `rev < INT_MIN / 10` or (`rev == INT_MIN / 10` and `digit < -8`) → return 0.
   4. `rev = rev * 10 + digit`.
3. Return `rev`.

Why 7 and 8? `INT_MAX = 2147483647` ends in 7, `INT_MIN = -2147483648` ends in 8.

## Dry Run

`x = 123`, `INT_MAX / 10 = 214748364`

| Step | x before | digit | overflow check | rev after | x after |
|---|---|---|---|---|---|
| 1 | 123 | 3 | 0 ≤ 214748364 ✓ | 3 | 12 |
| 2 | 12 | 2 | 3 ≤ 214748364 ✓ | 32 | 1 |
| 3 | 1 | 1 | 32 ≤ 214748364 ✓ | **321** | 0 |

## Complexity

- **Time:** O(log₁₀ |x|) — at most 10 iterations for a 32-bit number.
- **Space:** O(1).

## Edge Cases

- `x = 0` → loop never runs → 0.
- Trailing zeros (`120`) → leading zeros vanish naturally (`21`).
- `INT_MIN` → `abs(INT_MIN)` would overflow, which is why we avoid `abs` and let `%` keep the sign.
- Reversal that overflows → return 0.

## Follow-ups & Interview Tips

- Say *why* you check before multiplying: signed overflow is undefined behaviour in C++.
- If 64-bit is allowed, mention the simpler `long long rev` + final range check.
- Follow-up: **Palindrome Number** — reverse only half the digits and compare, which also avoids overflow.
- Follow-up: **String to Integer (atoi)** uses the exact same overflow guard.

## Related Problems

- [Count Digits](../01-count-digits/)
- [Palindrome Number](https://leetcode.com/problems/palindrome-number/)
- [String to Integer (atoi)](https://leetcode.com/problems/string-to-integer-atoi/)
- [Reverse Bits](https://leetcode.com/problems/reverse-bits/)
