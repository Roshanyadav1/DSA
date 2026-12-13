---
title: "Edit Distance"
number: 212
slug: 212-edit-distance
level: Intermediate
visualizer: edit-distance
difficulty: Medium
patterns: [2d-dp, string-dp]
link: https://leetcode.com/problems/edit-distance/
---

## Problem

Given strings `a` and `b`, return the minimum number of operations to convert `a` into `b`.
Allowed operations on `a`: **insert** a character, **delete** a character, **replace** a character.
(Also called Levenshtein distance.)

- **Input:** strings `a` (length n), `b` (length m)
- **Output:** minimum number of edits

## Example

```text
Input:  a = "horse", b = "ros"
Output: 3        (horse → rorse (replace h) → rose (delete r) → ros (delete e))

Input:  a = "intention", b = "execution"
Output: 5
```

## Approach

Work on prefixes and look at the **last characters**. If they are equal, no edit is needed for
them, so solve the shorter prefixes. Otherwise the last edit was one of three things, and each
one shrinks the problem:
- **replace** `a[i-1]` with `b[j-1]` → both shrink: `dp[i-1][j-1]`
- **delete** `a[i-1]` → `dp[i-1][j]`
- **insert** `b[j-1]` at the end of `a` → `dp[i][j-1]`

**Brute force:** recursion over the three choices, O(3^(n+m)).

**DP formulation**
- **State:** `dp[i][j]` = min edits to turn `a[0..i-1]` into `b[0..j-1]`.
- **Transition:** equal → `dp[i-1][j-1]`; else `1 + min(dp[i-1][j-1], dp[i-1][j], dp[i][j-1])`.
- **Base case:** `dp[i][0] = i` (delete everything), `dp[0][j] = j` (insert everything).
- **Fill order:** `i = 1 … n`, `j = 1 … m`.

**Recursion → memo → tabulation**
1. Memo `f(i, j)` on the (n+1) × (m+1) grid.
2. Tabulate row by row; answer `dp[n][m]`.
3. Only the previous row is needed → O(m) space with two rows.

## Dry Run

`a = "horse"` (rows), `b = "ros"` (columns):

| | "" | r | o | s |
|---|---|---|---|---|
| "" | 0 | 1 | 2 | 3 |
| h | 1 | 1 | 2 | 3 |
| o | 2 | 2 | 1 | 2 |
| r | 3 | 2 | 2 | 2 |
| s | 4 | 3 | 3 | 2 |
| e | 5 | 4 | 4 | **3** |

Answer `dp[5][3] = 3`.

## Complexity

- **Time:** O(n · m).
- **Space:** O(n · m), or O(m) with rolling rows.

## Edge Cases

- `a` empty → `m` inserts; `b` empty → `n` deletes.
- Identical strings → 0.
- Completely different, same length → `n` replaces.

## Tips & Tricks

- "Min operations to transform one string into another" → edit distance grid.
- The three neighbours map to operations: diagonal = replace, up = delete, left = insert.
- Don't forget the first row/column base cases (`i` and `j`), not zeros like LCS.
- If only insert/delete are allowed, the answer is `n + m − 2·LCS`.

## Interview Follow-ups

- Different costs per operation: weight each term in the `min`.
- One Edit Distance (LeetCode 161): O(n) two-pointer check.
- Print the sequence of operations by backtracking the table.
- Delete Operation for Two Strings (LeetCode 583): LCS-based.
