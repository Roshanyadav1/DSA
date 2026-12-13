---
title: "BFS traversal"
number: 176
slug: 176-bfs-traversal
level: Basic
visualizer: bfs-graph
related: dsa/14-graphs/problems/01-bfs-traversal
difficulty: Easy
patterns: [bfs, queue]
link: https://www.geeksforgeeks.org/problems/bfs-traversal-of-graph/1
---

> 📖 Full deep-dive with more approaches: [BFS Traversal of a Graph](../../../dsa/14-graphs/problems/01-bfs-traversal/)

## Problem

Given an undirected graph with `V` vertices (`0..V-1`) as an adjacency list `adj`, return the
Breadth-First Search order starting from vertex `0`. Neighbours are visited in the order they appear
in `adj[u]`.

- **Input:** `V`, `adj` (vector of vectors)
- **Output:** vector of vertices in BFS order

## Example

```text
Input:  adj = [[2,3,1], [0], [0,4], [0], [2]]

            0
          / | \
         2  3  1
         |
         4

Output: [0, 2, 3, 1, 4]
```

## Approach

BFS explores the graph **level by level**: everything 1 edge away, then 2 edges away, and so on.
A FIFO queue gives exactly that order: nodes discovered earlier are processed earlier.

1. Mark `0` visited and push it into a queue.
2. While the queue is not empty, pop `u` and append it to the answer.
3. For each neighbour `v` of `u` that is not visited, mark it visited **now** and push it.
4. Return the answer.

Marking at push time (not pop time) prevents the same node from being queued twice.

## Dry Run

| Step | Pop | Push (newly visited) | Queue after | Answer |
|---|---|---|---|---|
| 0 | - | 0 | [0] | [] |
| 1 | 0 | 2, 3, 1 | [2,3,1] | [0] |
| 2 | 2 | 4 | [3,1,4] | [0,2] |
| 3 | 3 | - | [1,4] | [0,2,3] |
| 4 | 1 | - | [4] | [0,2,3,1] |
| 5 | 4 | - | [] | [0,2,3,1,4] |

## Complexity

- **Time:** O(V + E), every vertex is pushed once and every adjacency list is scanned once.
- **Space:** O(V), for the visited array and the queue.

## Edge Cases

- Single vertex with no edges: answer is `[0]`.
- Disconnected graph: loop over all vertices and start a BFS from each unvisited one.
- Self-loops / parallel edges: the visited check handles them.

## Tips & Tricks

- "Shortest path in an **unweighted** graph", "minimum number of steps", "level order" all mean BFS.
- Mark visited when you **push**, not when you pop, or nodes enter the queue multiple times.
- Remember the template: queue + visited + `while (!q.empty())`. Grid BFS is the same with 4 directions.
- Store `dist[v] = dist[u] + 1` while pushing to get shortest distances for free.

## Interview Follow-ups

- Return the distance of every node from the source (unweighted shortest path).
- Multi-source BFS (e.g. Rotten Oranges, 01 Matrix): push all sources first.
- 0-1 BFS with a deque when edge weights are only 0 or 1.
- Print the BFS levels separately (process `q.size()` nodes per round).
