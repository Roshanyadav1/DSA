---
title: "Sudoku solver"
number: 120
slug: 120-sudoku-solver
level: Intermediate
difficulty: Hard
patterns: [backtracking, constraint-satisfaction, bit-manipulation]
link: https://leetcode.com/problems/sudoku-solver/
---

## Problem

Fill a partially completed `9 × 9` Sudoku board (`'.'` = empty) so that every row, every column,
and every `3 × 3` box contains the digits `1–9` exactly once. The puzzle is guaranteed to have a
unique solution; modify the board in place.

## Example

```text
Input:                     Output:
5 3 . | . 7 . | . . .      5 3 4 | 6 7 8 | 9 1 2
6 . . | 1 9 5 | . . .      6 7 2 | 1 9 5 | 3 4 8
. 9 8 | . . . | . 6 .      1 9 8 | 3 4 2 | 5 6 7
------+-------+------      ------+-------+------
8 . . | . 6 . | . . 3      8 5 9 | 7 6 1 | 4 2 3
4 . . | 8 . 3 | . . 1      4 2 6 | 8 5 3 | 7 9 1
7 . . | . 2 . | . . 6      7 1 3 | 9 2 4 | 8 5 6
------+-------+------      ------+-------+------
. 6 . | . . . | 2 8 .      9 6 1 | 5 3 7 | 2 8 4
. . . | 4 1 9 | . . 5      2 8 7 | 4 1 9 | 6 3 5
. . . | . 8 . | . 7 9      3 4 5 | 2 8 6 | 1 7 9
```

## Approach

**Intuition:** fill empty cells one at a time. For a cell, try only the digits not already used in
its row, column, and box. If some later cell has **no** legal digit, an earlier guess was wrong:
erase it and try the next digit. Keeping a 9-bit mask of used digits per row, column, and box makes
"which digits are legal here?" a single bitwise OR.

1. Scan the board once: for each filled cell set bit `d` in `rows[r]`, `cols[c]`, `boxes[(r/3)*3 + c/3]`.
2. Collect the list of empty cells.
3. `solve(k)`: if `k == empties.size()`, return `true` (board complete).
4. For cell `k`, `used = rows | cols | box`. For each digit `d` whose bit is not in `used`:
   place it, set the three bits, and if `solve(k+1)` succeeds return `true`; otherwise clear the bits and the cell.
5. If no digit works, return `false` (forces the caller to backtrack).

## Dry Run

First empty cells of the example (row 0):

| Cell | Row used | Col used | Box used | Candidates | Pick |
|------|----------|----------|----------|------------|------|
| (0,2) | 3 5 7 | 8 | 3 5 6 8 9 | 1 2 4 | 1 (later fails, retried → 4) |
| (0,3) | 3 5 7 (+placed) | 1 4 8 | 1 5 7 9 | 2 6 | … |
| … | … | … | … | … | backtracking settles on 4, 6, 8, 9, 1, 2 |

## Complexity

- **Time:** `O(9^m)` worst case for `m` empty cells; pruning makes real puzzles finish in milliseconds.
- **Space:** `O(m)` recursion depth (at most 81) plus 27 masks.

## Edge Cases

- Board already complete → return immediately.
- Invalid input (duplicate digit in a row) → no solution; `solve` returns `false`.
- Box index: `(r / 3) * 3 + c / 3`, a frequent source of bugs.

## Tips & Tricks

- Recognize it: fill cells under row/column/group constraints → backtracking with constraint sets.
- Return `bool` from the recursion so the first complete solution stops the whole search.
- Speed-up: always fill the empty cell with the **fewest** candidates first (MRV heuristic).
- Common mistake: forgetting to reset the cell to `'.'` when backtracking.

## Interview Follow-ups

- Valid Sudoku: only check a board, no solving (LeetCode 36).
- Count the number of solutions or prove uniqueness.
- Generalize to `n² × n²` boards, or solve with Dancing Links (Algorithm X).
