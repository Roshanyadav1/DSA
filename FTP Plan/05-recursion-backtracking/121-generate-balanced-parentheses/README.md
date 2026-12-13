---
title: "Generate balanced parentheses"
number: 121
slug: 121-generate-balanced-parentheses
level: Intermediate
difficulty: Medium
patterns: [backtracking, recursion]
link: https://leetcode.com/problems/generate-parentheses/
---

## Problem

Given `n` pairs of parentheses, generate every string of length `2n` made of `(` and `)` that is
**well-formed** (every `(` is closed in the correct order).

- **Input:** integer `n` (`1 ≤ n ≤ 8`).
- **Output:** all balanced strings (any order; the solution prints them in lexicographic order).

## Example

```text
Input:  n = 3
Output: ((())) (()()) (())() ()(()) ()()()

Input:  n = 1
Output: ()
```

## Approach

**Intuition:** do not generate all `2^(2n)` strings and filter. Instead, only ever build **valid
prefixes**. A prefix stays valid as long as:

- we have used fewer than `n` opening brackets → we may add `(`;
- we have more `(` than `)` so far → we may add `)`.

Every leaf reached this way is balanced, so no work is wasted.

Brute force: generate all `2^(2n)` strings and check each, `O(2^(2n) · n)`.

1. `dfs(cur, open, close)`: if `cur.size() == 2n`, record it.
2. If `open < n`: append `(`, recurse with `open + 1`, pop.
3. If `close < open`: append `)`, recurse with `close + 1`, pop.

## Dry Run

`n = 2`

| cur | open | close | Can add | Next |
|-----|------|-------|---------|------|
| "" | 0 | 0 | ( | "(" |
| "(" | 1 | 0 | ( and ) | "((" first |
| "((" | 2 | 0 | ) only | "(()" → "(())" record |
| "(" | 1 | 0 | ) (second branch) | "()" |
| "()" | 1 | 1 | ( only | "()(" → "()()" record |

## Complexity

- **Time:** `O(4^n / √n)`, the n-th Catalan number of results, each `O(n)` to build.
- **Space:** `O(n)` recursion depth and current string (excluding output).

## Edge Cases

- `n = 0` → one empty string `""` (if allowed).
- `n = 8` → 1430 strings (Catalan(8)); still instant.

## Tips & Tricks

- Recognize it: "generate all valid strings under a counting rule" → backtracking with counters, not filtering.
- Remember the two rules: `open < n` for `(`, `close < open` for `)`.
- Trying `(` before `)` yields lexicographic order for free.
- Common mistake: using `close < n` instead of `close < open`, which creates invalid strings like `)(`.

## Interview Follow-ups

- Count the balanced strings only → Catalan number `C(2n, n) / (n + 1)` or DP.
- Remove Invalid Parentheses (LeetCode 301): minimum removals, BFS/backtracking.
- Multiple bracket types `()[]{}`: track a stack instead of a counter.
- Longest Valid Parentheses substring (stack / DP).
