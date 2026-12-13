---
title: "Rotten Oranges (Graph BFS variation)"
number: 243
slug: 243-rotten-oranges
level: System Design & DSU
visualizer: rotten-oranges
difficulty: Medium
patterns: [multi-source-bfs, grid, graph]
link: https://leetcode.com/problems/rotting-oranges/
---

## Problem

You are given an `m × n` grid where `0` is an empty cell, `1` is a fresh orange and `2` is a rotten orange. Every minute, each rotten orange rots its fresh **4-directional** neighbours. Return the **minimum number of minutes** until no fresh orange remains, or `-1` if some fresh orange can never rot.

## Example

```text
Input:  grid = [[2,1,1],
                [1,1,0],
                [0,1,1]]
Output: 4
```

```text
Input:  grid = [[2,1,1],
                [0,1,1],
                [1,0,1]]
Output: -1     (the bottom-left orange is walled off)
```

```text
Input:  grid = [[0,2]]
Output: 0      (no fresh oranges at all)
```

## Approach

**Intuition:** Rot spreads like a wave from **all** rotten oranges at once. That is a BFS with **multiple sources**: push every initially rotten cell into the queue at time 0. BFS processes cells in increasing distance, so the layer number at which an orange first rots is the earliest minute it can rot. The answer is the number of layers needed to reach the last fresh orange.

Brute force: repeatedly scan the whole grid, rotting the neighbours of rotten cells, until nothing changes. That is O((m·n)²) in the worst case.

1. Scan the grid: push every `2` into the queue and count `fresh` (the number of `1`s).
2. `minutes = 0`. While the queue is not empty and `fresh > 0`, process **one full level** (the current queue size):
   - for each cell, look at its 4 neighbours. Each fresh neighbour becomes `2`, `fresh--`, and is pushed.
   - after the level, `minutes++`.
3. Return `fresh == 0 ? minutes : -1`.

## Dry Run

Example 1. Cells are `(row,col)`.

| Minute | Newly rotten | fresh left |
|--------|--------------|-----------|
| 0 | (0,0) (start) | 6 |
| 1 | (0,1), (1,0) | 4 |
| 2 | (0,2), (1,1) | 2 |
| 3 | (2,1) | 1 |
| 4 | (2,2) | 0 → answer 4 |

## Complexity

- **Time:** O(m·n), because each cell is enqueued at most once and checks 4 neighbours.
- **Space:** O(m·n), for the queue in the worst case (we mutate the grid instead of keeping a visited array).

## Edge Cases

- No fresh oranges: return `0`, even if there are no rotten ones.
- Fresh oranges but no rotten ones: return `-1`.
- A fresh orange isolated by empty cells: return `-1`.
- Stop the loop when `fresh == 0`. Otherwise the last level adds an extra minute.

## Tips & Tricks

- Many starting points spreading simultaneously and asking for the time: **multi-source BFS** (enqueue all sources first).
- Count the fresh cells up front. It gives both the `-1` check and the early exit in O(1).
- Process BFS **level by level** (`for (int s = q.size(); s--; )`) to count minutes.
- Common mistake: running a separate BFS from each rotten orange and taking a min. That is O(k·m·n) and unnecessary.
- The same template solves *Walls and Gates*, *01 Matrix* and *As Far from Land as Possible*.

## Interview Follow-ups

- Return the minute at which each orange rots (store the distance per cell).
- 8-directional spread, or rotting that takes different times per cell (use Dijkstra).
- Some cells are immune or rot only with two rotten neighbours (count hits per cell).
- 01 Matrix (LeetCode 542): distance to the nearest 0 for every cell.
