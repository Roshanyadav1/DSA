---
title: Count Digits
slug: count-digits
difficulty: Easy
order: 1
patterns: [math, digit-extraction]
companies: [TCS, Infosys, Amazon]
leetcode: https://www.geeksforgeeks.org/problems/count-digits5716/1
---

## Problem

Given a non-negative integer `n`, return how many digits it has. (The GFG version linked above
adds a twist: count only the digits that **evenly divide** `n` — the solution file solves both,
because the digit-extraction loop is identical.)

## Examples

```text
Input:  n = 12345
Output: 5
Explanation: digits are 1,2,3,4,5.
```

```text
Input:  n = 0
Output: 1
Explanation: "0" is written with one digit.
```

```text
Input:  n = 2446   (GFG variant: digits that divide n)
Output: 1
Explanation: 2446 % 2 == 0 (yes), 2446 % 4 == 2 (no), 2446 % 4 == 2 (no), 2446 % 6 == 4 (no).
Only the digit 2 divides 2446.
```

## Constraints

- `0 ≤ n ≤ 10⁹` (fits in `int`; use `long long` for up to 10¹⁸).

## Intuition

In base 10, `n % 10` is the **last digit** and `n / 10` **removes** it. Keep chopping off the last
digit until nothing is left; the number of chops is the number of digits. Each chop divides `n`
by 10, so the loop runs `log10(n) + 1` times — your first example of an **O(log n)** algorithm.

```
12345 -> 1234 -> 123 -> 12 -> 1 -> 0
   5 chops = 5 digits
```

## Approach 1: Brute Force

Convert to a string and return its length: `to_string(n).size()`. O(log n) time but also
O(log n) extra space for the string. Perfectly fine in practice; interviewers usually want the
arithmetic version to see that you understand `%` and `/`.

## Approach 2: Optimal

1. If `n == 0`, return 1 (the loop below would return 0).
2. Set `count = 0`.
3. While `n > 0`: `count++`, `n /= 10`.
4. Return `count`.

Math alternative: `floor(log10(n)) + 1` — O(1), but floating-point rounding can bite for huge
values, so the loop is the safe interview answer.

For the GFG variant, inside the loop take `d = x % 10` and increment when `d != 0 && n % d == 0`
(guard against dividing by a zero digit!).

## Dry Run

`n = 12345`

| Iteration | n before | last digit (n % 10) | count after | n after (n / 10) |
|---|---|---|---|---|
| 1 | 12345 | 5 | 1 | 1234 |
| 2 | 1234 | 4 | 2 | 123 |
| 3 | 123 | 3 | 3 | 12 |
| 4 | 12 | 2 | 4 | 1 |
| 5 | 1 | 1 | 5 | 0 |
| stop | 0 | — | **5** | — |

## Complexity

- **Time:** O(log₁₀ n) — `n` shrinks by a factor of 10 every iteration, i.e. O(number of digits).
- **Space:** O(1) — just a counter.

## Edge Cases

- `n = 0` → must return 1, not 0.
- Negative numbers (if allowed) → count digits of `abs(n)`; beware `abs(INT_MIN)` overflows, use `long long`.
- GFG variant: digit `0` must be skipped to avoid division by zero.

## Follow-ups & Interview Tips

- "Sum of digits", "product of digits", "reverse a number", "palindrome number" and "Armstrong
  number" are all the same loop with a different accumulator — memorise the pattern.
- Mention that the complexity is O(log n) *in the value* of n, which is O(number of digits).
- Digits in base `b`: replace 10 with `b` (`b = 2` counts bits).

## Related Problems

- [Reverse Integer](../05-reverse-integer/)
- [Palindrome Number](https://leetcode.com/problems/palindrome-number/)
- [Armstrong Numbers (GFG)](https://www.geeksforgeeks.org/problems/armstrong-numbers2727/1)
- [Add Digits](https://leetcode.com/problems/add-digits/)
