---
title: "Word search in grid"
number: 122
slug: 122-word-search-in-grid
level: Intermediate
related: dsa/08-recursion-backtracking/problems/04-word-search
difficulty: Medium
patterns: [backtracking, dfs, matrix]
link: https://leetcode.com/problems/word-search/
---

> 📖 Full deep-dive with more approaches: [Word Search](../../../dsa/08-recursion-backtracking/problems/04-word-search/)

## Problem

Given an `m × n` grid of letters and a `word`, return `true` if the word can be spelled by a path
of horizontally or vertically adjacent cells, using each cell **at most once**.

## Example

```text
board = A B C E
        S F C S
        A D E E

word = "ABCCED" → true   (A→B→C→C→E→D)
word = "SEE"    → true
word = "ABCB"   → false  (would reuse the B)
```

## Approach

**Intuition:** any cell matching `word[0]` could be the start. From there, walk to a neighbour that
matches the next letter; if the walk gets stuck, undo the last step and try another neighbour.
Overwriting the current cell with `'#'` marks it as "on the path", so it can't be reused, and
restoring it afterwards keeps the board intact for other starts.

Brute force is the same search without pruning on mismatches, which is never better; the DFS below
is the standard answer.

1. For every cell `(r, c)`, call `dfs(r, c, 0)`; return `true` if any succeeds.
2. `dfs(r, c, k)`: fail if out of bounds or `board[r][c] != word[k]` (this also rejects `'#'`).
3. If `k == word.size() - 1`, succeed.
4. Save the letter, set the cell to `'#'`, try the 4 neighbours with `k + 1`, restore the letter.

## Dry Run

`word = "ABCCED"`

| k | letter | cell | note |
|---|--------|------|------|
| 0 | A | (0,0) | start |
| 1 | B | (0,1) | right |
| 2 | C | (0,2) | right |
| 3 | C | (1,2) | down (right is E, mismatch) |
| 4 | E | (2,2) | down |
| 5 | D | (2,1) | left, last letter → true |

## Complexity

- **Time:** `O(m · n · 3^L)`: each start explores at most 3 new directions per step (`L` = word length).
- **Space:** `O(L)` recursion depth; marking in place needs no visited array.

## Edge Cases

- Word longer than `m · n` → `false` immediately.
- Single-cell board.
- Word needing the same cell twice (`"ABCB"`) must fail: that's why we mark cells.

## Tips & Tricks

- Recognize it: "path of adjacent cells spelling something, no reuse" → grid DFS + backtracking.
- Mark in place (`'#'`) and **always** restore, even when returning `true`, if the board is reused.
- Pruning: if the board's letter counts can't cover the word, return `false` before searching.
- Search from the rarer end of the word (reverse it if its last letter is rarer) to cut branches.

## Interview Follow-ups

- Word Search II: many words at once → build a Trie and DFS once (LeetCode 212).
- Allow diagonal moves (8 directions) or reuse of cells.
- Count all occurrences instead of returning on the first one.
