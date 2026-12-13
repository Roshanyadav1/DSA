---
title: N-Queens
slug: n-queens
difficulty: Hard
order: 5
patterns: [backtracking, recursion, constraint-satisfaction]
companies: [Amazon, Google, Apple, Microsoft, Meta]
leetcode: https://leetcode.com/problems/n-queens/
visualizer: n-queens
---

## Problem

Place `n` queens on an `n × n` chessboard so that no two queens attack each other (no two share a
row, column, or diagonal). Return **all distinct solutions**; each solution is a list of `n` strings
where `'Q'` is a queen and `'.'` is empty.

## Examples

```text
Input:  n = 4
Output: [[".Q..","...Q","Q...","..Q."],
         ["..Q.","Q...","...Q",".Q.."]]
Explanation: there are exactly two solutions for 4 queens.
```

```text
Input:  n = 1
Output: [["Q"]]
```

```text
Input:  n = 2   (also n = 3)
Output: []
Explanation: no arrangement works.
```

## Constraints

- `1 <= n <= 9`

## Intuition

Queens attack along rows, so **every row has exactly one queen**. That turns the problem into:
"for row 0, 1, …, n−1, choose a column" — a decision tree with depth `n` and at most `n` choices
per level. Backtracking places a queen row by row and backs up as soon as a row has no safe column.

**O(1) safety check.** A cell `(r, c)` is attacked if its column, its "\" diagonal or its "/"
diagonal already has a queen:

```text
 "\" diagonal: r − c is constant        "/" diagonal: r + c is constant
   c→ 0  1  2  3                          c→ 0  1  2  3
 r 0   0 -1 -2 -3                       r 0   0  1  2  3
   1   1  0 -1 -2                         1   1  2  3  4
   2   2  1  0 -1                         2   2  3  4  5
   3   3  2  1  0                         3   3  4  5  6
```

Keep three boolean arrays: `col[n]`, `diag1[2n−1]` indexed by `r − c + n − 1`, and `diag2[2n−1]`
indexed by `r + c`.

## Approach 1: Brute Force

Try every way to place `n` queens on `n²` cells — C(n², n) placements (≈ 4.4 billion for n = 8) —
and check each one. Slightly better: one queen per row → `nⁿ` arrangements, check each in O(n²).

- Time: **O(nⁿ · n²)** for the row-restricted version.
- Space: **O(n²)** board.

## Approach 2: Optimal

Row-by-row backtracking with O(1) conflict checks:

1. `solve(r)`: if `r == n` → all rows filled; record the board.
2. For each column `c` in `0..n−1`:
   1. If `col[c]` or `diag1[r−c+n−1]` or `diag2[r+c]` → attacked, skip (**prune**).
   2. **Choose:** place `'Q'` at `(r, c)`, mark the three arrays.
   3. **Explore:** `solve(r + 1)`.
   4. **Un-choose:** remove the queen, unmark the arrays.

## Dry Run

`n = 4` (columns tried left to right; `✗` = attacked)

| row | try col | status | board rows so far |
|---|---|---|---|
| 0 | 0 | place | Q... |
| 1 | 0 ✗, 1 ✗, 2 | place | Q... / ..Q. |
| 2 | 0 ✗, 1 ✗, 2 ✗, 3 ✗ | dead end → backtrack row 1 | |
| 1 | 3 | place | Q... / ...Q |
| 2 | 0 ✗, 1 | place | Q... / ...Q / .Q.. |
| 3 | 0 ✗, 1 ✗, 2 ✗, 3 ✗ | dead end → backtrack… row 0 | |
| 0 | 1 | place | .Q.. |
| 1 | 0 ✗, 1 ✗, 2 ✗, 3 | place | .Q.. / ...Q |
| 2 | 0 | place | .Q.. / ...Q / Q... |
| 3 | 0 ✗, 1 ✗, 2 | place → **solution 1** | .Q.. / ...Q / Q... / ..Q. |
| … | … | continue → col 2 in row 0 gives **solution 2** | ..Q. / Q... / ...Q / .Q.. |

## Complexity

- **Time: O(n!)** (upper bound) — row 0 has n options, row 1 at most n−1 safe columns, etc.; plus
  O(n²) to copy each solution. Pruning makes the real count much smaller.
- **Space: O(n²)** for the board (O(n) for the arrays and recursion depth).

## Edge Cases

- `n = 1` → `[["Q"]]`.
- `n = 2, 3` → no solutions, return empty.
- `n = 8` → 92 solutions; `n = 9` → 352.

## Follow-ups & Interview Tips

- *N-Queens II* ([LeetCode 52](https://leetcode.com/problems/n-queens-ii/)): count only — skip building strings.
- **Bitmask version:** represent cols/diagonals as integers; available positions =
  `~(cols | d1 | d2) & ((1<<n)−1)`, iterate with `x & -x`. Very fast.
- Explain the diagonal index trick (`r−c` / `r+c`) — it's the key insight interviewers look for.
- Symmetry: you can try only half of row-0 columns and mirror solutions.

## Related Problems

- [N-Queens II](https://leetcode.com/problems/n-queens-ii/)
- [Sudoku Solver](https://leetcode.com/problems/sudoku-solver/)
- [Word Search](../04-word-search/)
- [N-Queen Problem (GFG)](https://www.geeksforgeeks.org/problems/n-queen-problem0315/1)
