---
title: "Wildcard Matching"
number: 65
slug: 065-wildcard-matching
level: Advanced
difficulty: Hard
patterns: [dynamic-programming, greedy, two-pointers]
link: https://leetcode.com/problems/wildcard-matching/
---

## Problem

Implement wildcard matching of a string `s` against a pattern `p` where:

- `?` matches any **single** character.
- `*` matches **any sequence** of characters, including the empty one.

The match must cover the **entire** string.

- **Input:** `s` (lowercase), `p` (lowercase, `?`, `*`), lengths up to `2000`.
- **Output:** `true` / `false`.

## Example

```text
Input:  s = "aa",    p = "*"       Output: true
Input:  s = "cb",    p = "?a"      Output: false   ('b' ≠ 'a')
Input:  s = "adceb", p = "*a*b"    Output: true    ('*' = "", 'a', '*' = "dce", 'b')
```

## Approach

**Intuition:** unlike regex (#64), `*` stands alone. At a `*`, it either matches **nothing** (move on in
the pattern) or **absorbs one more character** of `s` (stay on the `*`). That's a clean 2D DP on prefixes.

`dp[i][j]` = does `s[0..i)` match `p[0..j)`?

1. `dp[0][0] = true`; `dp[0][j] = dp[0][j-1] && p[j-1] == '*'` (only leading stars match "").
2. For each `i, j`:
   - `p[j-1] == '*'`: `dp[i][j] = dp[i][j-1]` (star = empty) `|| dp[i-1][j]` (star eats `s[i-1]`).
   - `p[j-1] == '?'` or equals `s[i-1]`: `dp[i][j] = dp[i-1][j-1]`.
   - otherwise `false`.
3. Return `dp[n][m]`.

**Greedy alternative (O(1) space):** scan with two pointers; on `*` remember its position and the
current `s` index; on a mismatch, backtrack to "the last star absorbs one more char". Only the most
recent star ever needs to be revisited. Same worst-case time, but less memory.

## Dry Run

`s = "adceb"`, `p = "*a*b"`, showing `dp[i][j]` (T cells only)

| i \ j | "" | * | *a | *a* | *a*b |
|---|---|---|---|---|---|
| "" | T | T | F | F | F |
| a | F | T | T | T | F |
| ad | F | T | F | T | F |
| adc | F | T | F | T | F |
| adce | F | T | F | T | F |
| adceb | F | T | F | T | **T** |

## Complexity

- **Time:** O(n · m), with O(1) per cell (the greedy version is also O(n · m) worst case, often near-linear).
- **Space:** O(n · m) for the table, O(m) with rolling rows, O(1) for greedy.

## Edge Cases

- Pattern of only stars (`"***"`) matches anything, including `""`.
- Empty `s` with non-star characters in `p`: false.
- Consecutive stars behave like one star (you can collapse them first).
- `?` needs exactly one character; it never matches empty.

## Tips & Tricks

- Compare with regex: here `*` is **independent**, so it looks at `j-1` (not `j-2`).
- Star transitions: **left** (`dp[i][j-1]`, empty) or **up** (`dp[i-1][j]`, one more char).
- Initialize row 0 only through leading stars.
- Mention the greedy two-pointer version as a follow-up; it impresses but DP is safer to write.

## Interview Follow-ups

- Regular expression matching (#64) with `.` and `*` bound to the previous char.
- Space-optimize to one row.
- Count the number of ways a pattern can match.
- Match against a list of files (glob) efficiently: Trie of patterns or compile to an automaton.
