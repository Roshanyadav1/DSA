---
title: BFS Traversal of a Graph
slug: bfs-traversal
difficulty: Easy
order: 1
patterns: [graph, bfs, queue]
companies: [Amazon, Microsoft, Flipkart, Samsung]
leetcode: https://www.geeksforgeeks.org/problems/bfs-traversal-of-graph/1
visualizer: bfs-graph
---

## Problem

Given a connected undirected graph with `V` vertices numbered `0..V-1` as an **adjacency list**
`adj`, return its **Breadth-First Search** order starting from vertex `0`. Visit neighbours in the
order they appear in `adj[u]`.

(Also practise the shortest-distance variant: return `dist[v]` = minimum number of edges from 0 to `v`.)

## Examples

```text
Input:  adj = [[2,3,1], [0], [0,4], [0], [2]]

            0
          / | \
         2  3  1
         |
         4

Output: [0, 2, 3, 1, 4]
Explanation: start at 0; its neighbours in order are 2, 3, 1; then 2's unvisited neighbour 4.
```

```text
Input:  adj = [[1,2], [0,2,3], [0,1,3], [1,2]]     (edges 0-1, 0-2, 1-2, 1-3, 2-3)

         0 ----- 1
         |     / |
         |   /   |
         2 ----- 3

Output: [0, 1, 2, 3]
Distances from 0: [0, 1, 1, 2]
```

## Constraints

- `1 <= V, E <= 10^4`
- The graph is connected and undirected (for disconnected graphs, start a BFS from every unvisited vertex).

## Intuition

BFS spreads like a **ripple in water**: first the start node, then everything 1 edge away, then
everything 2 edges away, and so on.

```text
level 0:  0
level 1:  2  3  1      <- all neighbours of 0
level 2:  4            <- unvisited neighbours of level-1 nodes
```

To process nodes in exactly this order we need **FIFO**: nodes discovered earlier (closer) are
processed before nodes discovered later (farther) → a **queue**.

Because a graph (unlike a tree) can have **cycles** and multiple paths to a node, we must remember
which nodes we've already seen (`visited`) — otherwise 0 → 1 → 0 → 1 ... loops forever.

## Approach 1: Brute Force

Level-by-level "frontier rescanning": for `d = 0, 1, 2, ...` scan every vertex; if it is at
distance `d`, mark its unvisited neighbours as distance `d + 1`. Stop when a round marks nothing.

- Each round scans all V vertices and their edges → **O(V · (V + E))** in the worst case (a long path).
- The queue avoids the rescanning entirely.

## Approach 2: Optimal

1. `visited[0] = true`, push `0` into a queue.
2. While the queue is non-empty:
   1. Pop the front `u`, append it to the answer.
   2. For each neighbour `v` of `u` (in order): if not visited, mark `visited[v] = true` **now**
      and push `v`.
3. Return the answer.

Mark on **push**, not on pop: otherwise the same node can be pushed several times by different
neighbours before it's popped.

## Dry Run

Example 1: `adj = [[2,3,1],[0],[0,4],[0],[2]]`

| step | pop u | neighbours of u | newly pushed | queue after | order |
|---|---|---|---|---|---|
| 0 | — | — | 0 | [0] | |
| 1 | 0 | 2, 3, 1 | 2, 3, 1 | [2, 3, 1] | 0 |
| 2 | 2 | 0 (seen), 4 | 4 | [3, 1, 4] | 0 2 |
| 3 | 3 | 0 (seen) | — | [1, 4] | 0 2 3 |
| 4 | 1 | 0 (seen) | — | [4] | 0 2 3 1 |
| 5 | 4 | 2 (seen) | — | [] | 0 2 3 1 4 |

## Complexity

- **Time: O(V + E)** — every vertex is pushed/popped once, and every adjacency list is scanned once
  (each undirected edge appears twice → 2E).
- **Space: O(V)** — visited array + queue.

## Edge Cases

- Single vertex, no edges → `[0]`.
- **Disconnected graph** → loop `for s in 0..V-1: if !visited[s]: bfs(s)`.
- Self-loops / parallel edges → harmless thanks to `visited`.
- Directed graphs → same code; only the adjacency list construction changes.

## Follow-ups & Interview Tips

- **Shortest path in an unweighted graph** = BFS with `dist[v] = dist[u] + 1`; reconstruct the
  path with a `parent[]` array.
- **Multi-source BFS** (Rotting Oranges, Walls and Gates): push all sources at distance 0 first.
- **Level tracking**: snapshot `q.size()` per round, exactly like tree level-order.
- **Bipartite check**: BFS colouring with alternate colours.
- **0-1 BFS**: deque — push weight-0 edges to the front.

## Related Problems

- [Find if Path Exists in Graph](https://leetcode.com/problems/find-if-path-exists-in-graph/)
- [Rotting Oranges](https://leetcode.com/problems/rotting-oranges/)
- [Shortest Path in Binary Matrix](https://leetcode.com/problems/shortest-path-in-binary-matrix/)
- [Is Graph Bipartite?](https://leetcode.com/problems/is-graph-bipartite/)
- [Word Ladder](https://leetcode.com/problems/word-ladder/)
