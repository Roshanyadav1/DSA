---
title: "Floyd-Warshall algorithm"
number: 188
slug: 188-floyd-warshall-algorithm
level: Intermediate
difficulty: Medium
patterns: [floyd-warshall, all-pairs-shortest-path, dp]
link: https://www.geeksforgeeks.org/problems/implementing-floyd-warshall2042/1
---

## Problem

Given a directed weighted graph as an `n x n` matrix where `mat[i][j]` is the edge weight from `i` to
`j` (`-1` means no edge, `mat[i][i] = 0`), compute the shortest distance between **every pair** of
vertices in place. Pairs with no path stay `-1`.

- **Input:** `vector<vector<int>> mat`
- **Output:** the same matrix filled with all-pairs shortest distances

## Example

```text
Input:  [[ 0,  3, -1,  7],
         [ 8,  0,  2, -1],
         [ 5, -1,  0,  1],
         [ 2, -1, -1,  0]]
Output: [[0, 3, 5, 6],
         [5, 0, 2, 3],
         [3, 6, 0, 1],
         [2, 5, 7, 0]]
```

## Approach

DP over the set of **allowed intermediate vertices**. Let `d_k[i][j]` be the shortest `i -> j` path
that only passes through vertices `0..k`. Either the best path avoids `k` (`d_{k-1}[i][j]`) or goes
through it once (`d_{k-1}[i][k] + d_{k-1}[k][j]`). The `k` layer can be updated in place.

Brute force: run Dijkstra from every vertex, O(V·E log V), and it cannot handle negative edges.

1. Replace `-1` with INF.
2. For `k` in `0..n-1`, for `i`, for `j`: `d[i][j] = min(d[i][j], d[i][k] + d[k][j])`
   (skip if either half is INF).
3. Turn INF back into `-1`. If any `d[i][i] < 0`, there is a negative cycle.

**`k` must be the outermost loop**; that is the whole correctness argument.

## Dry Run

Selected updates:

| k | Update | Why |
|---|---|---|
| 0 | d[1][3] = 8+7 = 15, d[2][1] = 5+3 = 8, d[3][1] = 2+3 = 5 | go via 0 |
| 1 | d[0][2] = 3+2 = 5, d[3][2] = 5+2 = 7 | go via 1 |
| 2 | d[0][3] = 5+1 = 6, d[1][3] = 2+1 = 3, d[1][0] = 2+5 = 7 | go via 2 |
| 3 | d[1][0] = 3+2 = 5, d[2][0] = 1+2 = 3, d[2][1] = 1+5 = 6 | go via 3 |

## Complexity

- **Time:** O(n³), three nested loops.
- **Space:** O(1) extra, updated in place (O(n²) for the matrix itself).

## Edge Cases

- No path: keep `-1` (be careful to never add INF + something).
- Negative edges are fine; negative cycles show up as `d[i][i] < 0`.
- `n = 1`: matrix `[[0]]`.

## Tips & Tricks

- Small `n` (≤ 400) and "distance between every pair" means Floyd-Warshall.
- Memorise: **k-i-j** loop order. Putting `k` inside is a classic bug.
- Same triple loop computes transitive closure (`reach[i][j] |= reach[i][k] && reach[k][j]`).
- Check `d[i][i] < 0` afterwards to detect negative cycles.

## Interview Follow-ups

- Find the City With the Smallest Number of Neighbours at a Threshold Distance (LC 1334).
- Course Schedule IV (LC 1462): transitive closure.
- Reconstruct paths with a `next[i][j]` matrix.
