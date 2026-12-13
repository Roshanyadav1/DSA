---
title: "Flood fill algorithm"
number: 182
slug: 182-flood-fill-algorithm
level: Basic
visualizer: number-of-islands
difficulty: Easy
patterns: [flood-fill, grid-dfs]
link: https://leetcode.com/problems/flood-fill/
---

## Problem

An image is an `m x n` grid of integers (pixel colours). Given a start pixel `(sr, sc)` and a
`newColor`, repaint the start pixel and every pixel connected to it **4-directionally** that has the
same original colour. Return the modified image.

- **Input:** `image`, `sr`, `sc`, `newColor`
- **Output:** the image after the fill

## Example

```text
Input:  image = [[1,1,1],
                 [1,1,0],
                 [1,0,1]],  sr = 1, sc = 1, newColor = 2
Output:         [[2,2,2],
                 [2,2,0],
                 [2,0,1]]
The bottom-right 1 is not 4-connected to the start, so it stays 1.
```

## Approach

This is the "paint bucket" tool. The region to repaint is exactly the connected component of the
start pixel among pixels with the original colour. DFS from the start and recolour as you go; the
new colour itself acts as the visited marker.

1. Let `orig = image[sr][sc]`. If `orig == newColor`, return immediately (otherwise DFS loops forever).
2. `fill(r, c)`: if out of bounds or `image[r][c] != orig`, return.
3. Set `image[r][c] = newColor`, then recurse into the 4 neighbours.

## Dry Run

`orig = 1`, start (1,1):

| Call | Pixel colour | Action |
|---|---|---|
| (1,1) | 1 | paint 2, recurse |
| (2,1) | 0 | stop |
| (0,1) | 1 | paint 2 → visits (0,0), (0,2) |
| (0,0) | 1 | paint 2 → visits (1,0) |
| (1,0) | 1 | paint 2 → visits (2,0) |
| (2,0) | 1 | paint 2 |
| (1,2) | 0 | stop |
| (2,2) | never reached | stays 1 |

## Complexity

- **Time:** O(m·n), each pixel is painted at most once.
- **Space:** O(m·n), recursion depth in the worst case (BFS queue as alternative).

## Edge Cases

- `newColor == orig`: return the image unchanged (the classic infinite-recursion bug).
- 1x1 image.
- Start pixel isolated: only it changes.

## Tips & Tricks

- Flood fill is the building block for Number of Islands, Surrounded Regions, and Max Area of Island.
- Recolouring in place doubles as the visited set, no extra memory needed.
- Always handle `orig == newColor` first.
- 8-directional variants just add the 4 diagonal moves.

## Interview Follow-ups

- Surrounded Regions (LC 130): flood fill from the border first.
- Max Area of Island / count regions.
- Implement it iteratively with a queue to avoid stack overflow on huge images.
