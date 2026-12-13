---
title: "Rotten oranges problem"
number: 183
slug: 183-rotten-oranges-problem
level: Basic
visualizer: rotten-oranges
difficulty: Medium
patterns: [multi-source-bfs, grid-bfs]
link: https://leetcode.com/problems/rotting-oranges/
---

## Problem

A grid holds `0` (empty), `1` (fresh orange) and `2` (rotten orange). Every minute, each fresh orange
4-directionally adjacent to a rotten one becomes rotten. Return the minimum number of minutes until
no fresh orange is left, or `-1` if that is impossible.

- **Input:** `vector<vector<int>> grid`
- **Output:** minutes, or `-1`

## Example

```text
Input:  [[2,1,1],
         [1,1,0],
         [0,1,1]]
Output: 4

Input:  [[2,1,1],
         [0,1,1],
         [1,0,1]]
Output: -1     (bottom-left orange can never be reached)
```

## Approach

Rot spreads one step per minute from **all** rotten oranges at once, which is exactly BFS levels
started from many sources at the same time (**multi-source BFS**). The answer is the number of
levels needed to reach the last fresh orange.

Brute force: simulate minute by minute, scanning the whole grid each time, O((m·n)²).

Optimal:

1. Push every rotten cell into the queue and count `fresh` oranges.
2. While the queue is not empty and `fresh > 0`: process one whole level (`q.size()` cells), rotting
   fresh neighbours (`fresh--`, push them). After each level, `minutes++`.
3. Return `fresh == 0 ? minutes : -1`.

## Dry Run

Example 1 (`fresh = 6` initially):

| Minute | Newly rotten | fresh left |
|---|---|---|
| 0 | start: (0,0) | 6 |
| 1 | (0,1), (1,0) | 4 |
| 2 | (0,2), (1,1) | 2 |
| 3 | (2,1) | 1 |
| 4 | (2,2) | 0 |

## Complexity

- **Time:** O(m·n), each cell enters the queue at most once.
- **Space:** O(m·n), the queue in the worst case.

## Edge Cases

- No fresh oranges at all: answer `0` (even with no rotten ones).
- Fresh oranges but no rotten ones: `-1`.
- An isolated fresh orange surrounded by empty cells: `-1`.

## Tips & Tricks

- "Spreads simultaneously from several places" / "minimum time for all to be affected" means multi-source BFS.
- Push **all** sources before starting; don't run a BFS per source.
- Count fresh oranges up front so the final check is O(1).
- Loop while `fresh > 0` too, otherwise you count one extra minute for the last level.

## Interview Follow-ups

- 01 Matrix / Walls and Gates: distance to the nearest source cell.
- As Far from Land as Possible (LC 1162).
- Return the time each orange rots (store levels in a dist grid).
