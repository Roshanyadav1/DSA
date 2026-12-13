---
title: "N-Queens problem"
number: 119
slug: 119-n-queens-problem
level: Intermediate
visualizer: n-queens
related: dsa/08-recursion-backtracking/problems/05-n-queens
difficulty: Hard
patterns: [backtracking, constraint-satisfaction]
link: https://leetcode.com/problems/n-queens/
---

> 📖 Full deep-dive with more approaches: [N-Queens](../../../dsa/08-recursion-backtracking/problems/05-n-queens/)

## Problem

Place `n` queens on an `n × n` chessboard so that no two attack each other (no shared row, column,
or diagonal). Return all distinct boards, using `'Q'` for a queen and `'.'` for an empty cell.

## Example

```text
Input:  n = 4
Output: 2 solutions
.Q..      ..Q.
...Q      Q...
Q...      ...Q
..Q.      .Q..
```

## Approach

**Intuition:** every row must contain exactly one queen, so place queens **row by row** and only
choose the column. A square is safe if its column, its `\` diagonal (`r - c` constant) and its `/`
diagonal (`r + c` constant) are all free. Three boolean arrays make that check `O(1)`, and an unsafe
square prunes the whole subtree below it.

Brute force: try all `C(n², n)` placements and validate each, hopeless beyond tiny `n`.

1. `solve(r)`: if `r == n`, record the board.
2. For each column `c`: skip if `col[c]`, `d1[r-c+n-1]`, or `d2[r+c]` is taken.
3. Place the queen, mark the three arrays, call `solve(r+1)`.
4. Remove the queen and unmark (backtrack).

## Dry Run

`n = 4` (queen column per row)

| Row 0 | Row 1 | Row 2 | Row 3 | Outcome |
|-------|-------|-------|-------|---------|
| 0 | 2 | none safe | - | backtrack |
| 0 | 3 | 1 | none safe | backtrack |
| 1 | 3 | 0 | 2 | **solution 1** |
| 2 | 0 | 3 | 1 | **solution 2** |
| 3 | 0 | 2 | none safe | backtrack |

## Complexity

- **Time:** `O(n!)` upper bound: row `k` has at most `n - k` free columns; plus `O(n²)` to copy each solution.
- **Space:** `O(n²)` for the board, `O(n)` for the arrays and recursion.

## Edge Cases

- `n = 1` → one solution `["Q"]`.
- `n = 2` and `n = 3` → no solutions.
- `n = 8` → 92 solutions (a good sanity check).

## Tips & Tricks

- Recognize it: "place items so no two conflict" → one decision per row + constraint arrays.
- Diagonal ids: `r - c + n - 1` for `\` and `r + c` for `/`; both arrays have size `2n - 1`.
- Common mistake: only checking columns and forgetting one of the diagonals.
- Bitmask version (`cols | d1 | d2` as ints) is the fastest for counting.

## Interview Follow-ups

- N-Queens II: return only the count (LeetCode 52).
- Find just one solution, or a solution for huge `n` (constructive pattern exists).
- Place `n` queens when some squares are blocked.
