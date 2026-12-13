---
title: "Snake and ladder problem"
number: 195
slug: 195-snake-and-ladder-problem
level: Intermediate
difficulty: Medium
patterns: [bfs, implicit-graph]
link: https://www.geeksforgeeks.org/problems/snake-and-ladder-problem4816/1
---

## Problem

A board has cells `1..30`. You start at cell 1 and roll a die (1–6) each turn; you can choose the
outcome. Some cells start a **ladder** (jump up) or a **snake** (slide down), given as `N` pairs
`(from, to)`. Return the minimum number of throws to reach cell 30. (LeetCode 909 is the same idea on
an `n x n` boustrophedon board.)

- **Input:** `N`, array `arr` of `2N` numbers: pairs `arr[2i] -> arr[2i+1]`
- **Output:** minimum number of dice throws

## Example

```text
Input:  N = 8
        ladders: 3->22, 5->8, 11->26, 20->29
        snakes:  17->4, 19->7, 27->1, 21->9
Output: 3
        1 --(roll 2)--> 3, ladder to 22
        22 --(roll 6)--> 28
        28 --(roll 2)--> 30
```

## Approach

Each cell is a node; from cell `c` there are up to 6 edges, to `c+1..c+6` (after following any snake
or ladder at the landing cell). Every throw costs 1, so the minimum number of throws is the
**BFS** shortest path from 1 to 30.

1. Build `jump[c]` = destination of the snake/ladder starting at `c`, or `c` itself.
2. BFS from cell 1 with `dist[1] = 0`.
3. Pop `c`; for `d = 1..6`, `nxt = c + d` (stop beyond 30), then `nxt = jump[nxt]`.
   If unvisited, `dist[nxt] = dist[c] + 1` and push it.
4. Return `dist[30]` (or -1 if never reached).

## Dry Run

| Throws | Cells reached at this level |
|---|---|
| 0 | 1 |
| 1 | 2, 22 (via 3), 4, 8 (via 5), 6, 7 |
| 2 | 23, 24, 25, 26, 28 (from 22; 27 is a snake to 1, already seen), 9, 10, 12, 13, 14 |
| 3 | 29, 30 (from 28) → **answer 3** |

## Complexity

- **Time:** O(cells · 6) = O(30) here, O(n²) for an `n x n` board.
- **Space:** O(cells), the dist array and queue.

## Edge Cases

- Landing on a snake/ladder start applies it once (no chaining in the standard rules).
- Snake that leads back to an earlier cell: visited check prevents loops.
- Unreachable target (every path blocked by snakes): return -1.

## Tips & Tricks

- "Minimum moves on a board with jumps" is BFS, not DP (snakes create back edges, so DP order breaks).
- Apply the jump **before** checking visited and pushing.
- The visited cell is the cell **after** the jump.
- For LC 909, write a helper converting a square number to `(row, col)` with alternating direction.

## Interview Follow-ups

- Snakes and Ladders on an `n x n` board (LC 909).
- Return the actual sequence of throws (store parents).
- Probability / expected number of throws with a fair die (Markov chain / DP).
