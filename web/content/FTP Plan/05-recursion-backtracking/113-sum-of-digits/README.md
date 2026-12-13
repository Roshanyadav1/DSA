---
title: "Sum of digits"
number: 113
slug: 113-sum-of-digits
level: Basic
related: dsa/00-foundations/problems/01-count-digits
difficulty: Easy
patterns: [recursion, digit-extraction]
link: https://www.geeksforgeeks.org/problems/sum-of-digits1742/1
---

> 📖 Full deep-dive with more approaches: [Count Digits](../../../dsa/00-foundations/problems/01-count-digits/)

## Problem

Given a non-negative integer `n`, return the sum of its decimal digits, using recursion.

- **Input:** integer `n` (`0 ≤ n ≤ 10^18`).
- **Output:** sum of the digits of `n`.

## Example

```text
Input:  n = 12345
Output: 15        (1 + 2 + 3 + 4 + 5)

Input:  n = 9005
Output: 14
```

## Approach

**Intuition:** `n % 10` is the last digit and `n / 10` is the number with that digit removed. So
`sum(n) = (n % 10) + sum(n / 10)`, and the problem shrinks by one digit per call until `n == 0`.
This is the same digit-extraction loop used in *Count Digits*, just adding instead of counting.

1. Base case: if `n == 0`, return `0`.
2. Return `n % 10 + digitSum(n / 10)`.

## Dry Run

`n = 12345`

| Call n | n % 10 | n / 10 | returns |
|--------|--------|--------|---------|
| 12345 | 5 | 1234 | 5 + 10 = 15 |
| 1234 | 4 | 123 | 4 + 6 = 10 |
| 123 | 3 | 12 | 3 + 3 = 6 |
| 12 | 2 | 1 | 2 + 1 = 3 |
| 1 | 1 | 0 | 1 + 0 = 1 |
| 0 | - | - | 0 (base) |

## Complexity

- **Time:** `O(d)` = `O(log10 n)`, one call per digit.
- **Space:** `O(d)` recursion stack (`O(1)` with a loop).

## Edge Cases

- `n = 0` → `0`.
- Negative numbers: take `abs(n)` first (careful with `LLONG_MIN`).
- Numbers larger than `10^18` come as strings: sum `s[i] - '0'`.

## Tips & Tricks

- Recognize it: anything "per digit" → `% 10` to read, `/ 10` to drop.
- The base case is `n == 0`, not `n < 10` (both work, but `n == 0` is the simplest to reason about).
- Use `long long` for big inputs; the digit sum itself is at most `9 × 19 = 171`.
- Same skeleton solves: reverse a number, count digits, palindrome number, Armstrong number.

## Interview Follow-ups

- Repeated digit sum until one digit (digital root): `1 + (n - 1) % 9` for `n > 0`.
- Sum of digits of a number given as a string of length `10^5`.
- Count numbers in `[L, R]` with digit sum `S` (digit DP).
