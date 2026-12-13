---
title: "Convert string to integer (atoi)"
number: 48
slug: 048-convert-string-to-integer
level: Basic
difficulty: Medium
patterns: [parsing, simulation, overflow-handling]
link: https://leetcode.com/problems/string-to-integer-atoi/
---

## Problem

Implement `myAtoi(s)`, which converts a string to a 32-bit signed integer like C's `atoi`:

1. Skip leading spaces.
2. Read an optional `'+'` or `'-'` sign.
3. Read digits until a non-digit or the end of the string; ignore the rest.
4. If no digits were read, the result is `0`.
5. Clamp the result to `[-2³¹, 2³¹ - 1]` on overflow.

- **Input:** a string `s` (`0 ≤ |s| ≤ 200`; letters, digits, spaces, `+ - .`).
- **Output:** the parsed `int`.

## Example

```text
Input:  s = "   -42"           Output: -42
Input:  s = "4193 with words"  Output: 4193
Input:  s = "words and 987"    Output: 0            (first non-space is not a digit/sign)
Input:  s = "-91283472332"     Output: -2147483648  (clamped)
```

## Approach

**Intuition:** this is a **state machine** read left to right: spaces, then sign, then digits, then
stop. The only hard part is overflow: you must detect it *before* `result * 10 + d` overflows an
`int`. Check `result > (INT_MAX - d) / 10` before multiplying; if true, clamp immediately.

1. `i = 0`; skip `' '` while `i < n`.
2. `sign = 1`; if `s[i]` is `'+'` or `'-'`, set the sign and `i++`.
3. `result = 0`. While `i < n` and `s[i]` is a digit:
   1. `d = s[i] - '0'`.
   2. If `result > (INT_MAX - d) / 10`, return `sign == 1 ? INT_MAX : INT_MIN`.
   3. `result = result * 10 + d`, `i++`.
4. Return `sign * result`.

Clamping negatives to `INT_MIN` works because `|INT_MIN| = INT_MAX + 1`: any magnitude above
`INT_MAX` with a minus sign is `≤ INT_MIN`.

## Dry Run

`s = "  -42a"`

| i | s[i] | phase | sign | result |
|---|---|---|---|---|
| 0,1 | ␣ | skip spaces | 1 | 0 |
| 2 | - | sign | -1 | 0 |
| 3 | 4 | digit | -1 | 4 |
| 4 | 2 | digit | -1 | 42 |
| 5 | a | stop | -1 | 42 |

Return `-1 × 42 = -42`.

## Complexity

- **Time:** O(n), since each character is examined at most once.
- **Space:** O(1).

## Edge Cases

- Empty string or only spaces: `0`.
- Sign with no digits (`"+"`, `"-abc"`): `0`.
- Two signs (`"+-12"`): `0`, because only one sign is allowed.
- Leading zeros (`"0032"`): `32`.
- Overflow both ways: `"2147483648"` gives `INT_MAX`, `"-2147483649"` gives `INT_MIN`.
- Decimal point stops parsing: `"3.14"` gives `3`.

## Tips & Tricks

- Recognize it: "parse a number from a string, with rules" means a careful **linear scan with phases**.
- The overflow check must happen **before** the multiply; checking after is already undefined behavior.
- A shortcut is to accumulate in `long long` and clamp as soon as it exceeds `INT_MAX`, but mention why
  the pure `int` check is better.
- Only skip spaces at the start; spaces after the sign or between digits stop parsing.
- Walk through every rule with one test each; interviewers grade this on edge cases.

## Interview Follow-ups

- Valid Number (LeetCode 65): validate decimals and exponents (DFA).
- Reverse Integer (LeetCode 7): the same pre-multiply overflow check.
- Parse with a different base (binary/hex) or support underscores as separators.
- Implement `itoa` (integer to string) including `INT_MIN`.
