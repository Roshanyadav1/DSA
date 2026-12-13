---
title: "Knight’s tour problem"
number: 125
slug: 125-knights-tour-problem
level: Advanced
difficulty: Hard
patterns: [backtracking, heuristic-search, matrix]
link: https://www.geeksforgeeks.org/the-knights-tour-problem/
---

## Problem

Place a knight on cell `(0, 0)` of an `n × n` chessboard. Find a sequence of knight moves that
visits **every cell exactly once** (an open tour). Output the board where each cell holds the step
number (`0 … n²-1`) at which it is visited, or report that no tour exists.

## Example

```text
Input:  n = 5, start = (0, 0)
Output (one valid tour, step numbers):
 0 21 10 15  6
11 16  7 20  9
24  1 22  5 14
17 12  3  8 19
 2 23 18 13  4

Input:  n = 3
Output: no tour (the center cell is unreachable)
```

## Approach

**Intuition:** this is a path search: from the current square try each of the 8 knight moves to an
unvisited square, and backtrack when stuck. Plain backtracking tries moves in a fixed order and can
take astronomically long even for `n = 8`. **Warnsdorff's heuristic** fixes this: always move to the
square with the **fewest onward moves**. Squares that are hard to reach (corners, edges) get visited
early, before they become dead ends. With the heuristic the first branch almost always succeeds,
and keeping backtracking underneath makes the search still correct when it doesn't.

Brute force: backtracking in fixed move order, `O(8^(n²))` worst case.

1. Fill the board with `-1`; set `board[0][0] = 0`.
2. `solve(r, c, step)`: if `step == n²`, return `true`.
3. List the legal next squares and sort them by their degree (number of unvisited onward squares).
4. For each in that order: set its step, recurse with `step + 1`; on failure reset it to `-1`.
5. Return `false` if none works.

## Dry Run

`n = 5` from `(0,0)` (degree = onward moves still available)

| step | at | candidates (degree) | pick |
|------|----|---------------------|------|
| 0 | (0,0) | (2,1):5, (1,2):5 | (2,1) (tie → first in move order) |
| 1 | (2,1) | (4,0):1, (4,2):3, (3,3), (1,3), (0,2) | (4,0): the corner, degree 1 |
| 2 | (4,0) | (3,2) only | (3,2) |
| … | … | … | continues the same way until step 24 |

## Complexity

- **Time:** `O(8^(n²))` worst case for pure backtracking; with Warnsdorff ordering it is near `O(n²)`
  in practice (each step sorts at most 8 moves).
- **Space:** `O(n²)` for the board and recursion depth.

## Edge Cases

- `n = 1` → trivial tour.
- `n = 2, 3, 4` → no open tour exists from a corner; the search must terminate and report it.
- Starting squares other than corners: some boards have tours only from certain squares (e.g. `n = 5` needs an "even" color start).

## Tips & Tricks

- Recognize it: "visit every cell exactly once with fixed moves" → Hamiltonian path on a grid graph → backtracking + ordering heuristic.
- Store moves as `dr = {2,1,-1,-2,-2,-1,1,2}`, `dc = {1,2,2,1,-1,-2,-2,-1}`.
- Using the board itself (`-1` = unvisited) as the visited array keeps the code short.
- Common mistake: forgetting to reset the cell to `-1` on backtrack.

## Interview Follow-ups

- Closed tour (last square attacks the first).
- Knight Probability in Chessboard (LeetCode 688) and Minimum Knight Moves (BFS, LeetCode 1197).
- Check whether a given sequence is a valid tour (LeetCode 2596).
