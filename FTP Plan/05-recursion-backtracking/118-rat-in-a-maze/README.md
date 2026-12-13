---
title: "Rat in a maze"
number: 118
slug: 118-rat-in-a-maze
level: Intermediate
difficulty: Medium
patterns: [backtracking, dfs, matrix]
link: https://www.geeksforgeeks.org/problems/rat-in-a-maze-problem/1
---

## Problem

A rat starts at the top-left cell `(0, 0)` of an `n × n` grid and wants to reach the bottom-right
cell `(n-1, n-1)`. `1` means open, `0` means blocked. It can move **D**own, **L**eft, **R**ight,
**U**p, and it may not visit a cell twice in the same path.

- **Input:** the grid `maze`.
- **Output:** every path as a string of moves, in lexicographic order. Empty list if none exist.

## Example

```text
Input:
1 0 0 0
1 1 0 1
1 1 0 0
0 1 1 1
Output: DDRDRR DRDDRR

Input:
1 0
1 0
Output: (none)
```

## Approach

**Intuition:** at every cell the rat has at most four choices. Try one, walk as far as it goes,
and when it dead-ends, **step back** and try the next one. Marking the current cell as visited
while it is on the path stops the rat from walking in circles; unmarking it on the way back lets
other paths reuse it. Trying directions in alphabetical order `D, L, R, U` produces the answers
already sorted.

1. If `maze[0][0] == 0` (or the target is blocked), return no paths.
2. `dfs(r, c, path)`: if `(r, c)` is the target, record `path` and return.
3. Mark `(r, c)` visited.
4. For each direction in order `D, L, R, U`: if the next cell is inside, open, and unvisited,
   recurse with `path + dir`.
5. Unmark `(r, c)` (backtrack).

## Dry Run

Maze from the example (first path found, then the backtrack):

| Cell | Tried | Result |
|------|-------|--------|
| (0,0) | D | go (1,0) |
| (1,0) | D | go (2,0) |
| (2,0) | D blocked, L out, R | go (2,1) |
| (2,1) | D | go (3,1) |
| (3,1) | D out, L blocked, R | go (3,2) → R (3,3): record **DDRDRR** |
| (2,1) | R blocked, U | (1,1) dead end, back up to (1,0) |
| (1,0) | L out, R | (1,1) → D (2,1) → D (3,1) → RR: record **DRDDRR** |

## Complexity

- **Time:** `O(4^(n²))` worst case in theory (in practice `O(3^(n²))`, since the cell we came from is visited).
- **Space:** `O(n²)` for the visited grid and recursion depth up to `n²`.

## Edge Cases

- Start or destination blocked → empty result.
- `n = 1` with an open cell → one empty path `""`.
- No path at all → return an empty list (GFG expects `-1` printed in that case).

## Tips & Tricks

- Recognize it: "find **all** paths in a grid with obstacles" → DFS + backtracking with a visited mark.
- Keep direction arrays in sorted order (`"DLRU"`, `dr = {1,0,0,-1}`, `dc = {0,-1,1,0}`) to avoid sorting later.
- You can mark visited by setting `maze[r][c] = 0` temporarily and restoring it, which saves the extra grid.
- Common mistake: forgetting to unmark, which hides valid paths that share cells.

## Interview Follow-ups

- Only count the paths, or only find **one** path (return `true` as soon as you reach the target).
- Shortest path in a binary maze: use BFS, not backtracking.
- Allow jumps of up to `maze[r][c]` cells (GFG "Rat in a maze with multiple steps").
- Unique paths with only right/down moves → DP, `O(n²)`.
