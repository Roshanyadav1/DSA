---
title: "Regular Expression Matching"
number: 64
slug: 064-regular-expression-matching
level: Advanced
difficulty: Hard
patterns: [dynamic-programming, 2d-dp]
link: https://leetcode.com/problems/regular-expression-matching/
---

## Problem

Implement regular-expression matching of a string `s` against a pattern `p` that supports:

- `.` matches any single character.
- `*` matches **zero or more** of the **preceding** element.

The match must cover the **entire** string.

- **Input:** `s` (`1 ≤ |s| ≤ 20`, lowercase), `p` (`1 ≤ |p| ≤ 20`, lowercase plus `.` and `*`; every `*`
  has a valid preceding character).
- **Output:** `true` / `false`.

## Example

```text
Input:  s = "aa",  p = "a*"      Output: true    ('*' repeats 'a' twice)
Input:  s = "ab",  p = ".*"      Output: true    (".*" = any string)
Input:  s = "aab", p = "c*a*b"   Output: true    (c* takes zero c's)
Input:  s = "mississippi", p = "mis*is*p*."   Output: false
```

## Approach

**Intuition:** `x*` is a unit with two choices: use it **zero times** (skip `x*` in the pattern), or use
it **once more** (if the current character matches `x`, consume one character of `s` and stay on `x*`).
Branching choices over two string positions means DP on `(i, j)`.

`dp[i][j]` = does `s[0..i)` match `p[0..j)`?

1. `dp[0][0] = true`. For empty `s`: `dp[0][j] = (p[j-1] == '*') && dp[0][j-2]` (things like `a*b*` match "").
2. For `i = 1..n`, `j = 1..m`:
   - If `p[j-1] == '*'`:
     `dp[i][j] = dp[i][j-2]` (zero copies) **or** (`match(s[i-1], p[j-2])` **and** `dp[i-1][j]`) (one more copy).
   - Else: `dp[i][j] = match(s[i-1], p[j-1]) && dp[i-1][j-1]`.
   - `match(c, x)` is `x == '.' || x == c`.
3. Return `dp[n][m]`.

Brute force: plain recursion over the same two choices, exponential without memoization.

## Dry Run

`s = "aab"`, `p = "c*a*b"` (rows = prefix of s, columns = prefix of p)

| i \ j | "" | c | c* | c*a | c*a* | c*a*b |
|---|---|---|---|---|---|---|
| "" | T | F | T | F | T | F |
| a | F | F | F | T | T | F |
| aa | F | F | F | F | T | F |
| aab | F | F | F | F | F | **T** |

`dp[3][5]`: `b == b` and `dp[2][4]` ("aa" vs "c*a*") is true.

## Complexity

- **Time:** O(n · m), one O(1) cell update per pair.
- **Space:** O(n · m) (reducible to O(m) with two rows).

## Edge Cases

- Patterns that match empty: `"a*"`, `"a*b*c*"`, `".*"`.
- `".*"` matches everything, including `"ab"`.
- A literal mismatch with no star after it: immediately false along that path.
- `*` always refers to the single preceding character, never a group.

## Tips & Tricks

- Two strings + "full match" + choices means **2D DP on prefixes**.
- For `*` look **two** columns back (`j-2`): the star and its character form one token.
- Initialize row 0 for patterns like `a*b*` that can vanish; forgetting it is the #1 bug.
- Top-down with memo on `(i, j)` is often easier to derive in an interview, then convert.

## Interview Follow-ups

- Wildcard matching (#65): `*` matches any sequence by itself (simpler recurrence).
- Add `+` (one or more) or `?` (zero or one) operators.
- Return the number of ways to match.
- Space-optimize to O(m).
