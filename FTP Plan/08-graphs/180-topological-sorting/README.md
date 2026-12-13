---
title: "Topological sorting"
number: 180
slug: 180-topological-sorting
level: Basic
visualizer: topological-sort
difficulty: Medium
patterns: [topological-sort, bfs, dfs]
link: https://www.geeksforgeeks.org/problems/topological-sort/1
---

## Problem

Given a **directed acyclic graph** (DAG) with `V` vertices (`0..V-1`), return any ordering of the
vertices such that for every edge `u -> v`, `u` comes before `v`.

- **Input:** `V`, `adj` (directed edges)
- **Output:** a vector with a valid topological order

## Example

```text
Input:  V = 6, edges = 5->2, 5->0, 4->0, 4->1, 2->3, 3->1
Output: [4, 5, 2, 0, 3, 1]     (Kahn's, smallest-index-first queue order)
        [5, 4, 2, 3, 1, 0] is also valid
```

## Approach

A node with **in-degree 0** has no prerequisites, so it can safely go first. Removing it may free
other nodes. Repeating this is **Kahn's algorithm**.

1. Compute `indeg[v]` for every vertex.
2. Push all vertices with `indeg == 0` into a queue.
3. Pop `u`, append it to the order, and for each edge `u -> v` decrement `indeg[v]`; push `v` when it reaches 0.
4. If the order has fewer than `V` nodes, the graph had a cycle (no topological order).

DFS alternative: run DFS, push a node onto a stack **after** all its descendants finish
(post-order), then reverse. A node finishes only after everything that depends on it.

## Dry Run

indeg initially: `0:2, 1:2, 2:1, 3:1, 4:0, 5:0`

| Pop | Decrement | Newly zero | Queue after | Order |
|---|---|---|---|---|
| - | - | 4, 5 | [4,5] | [] |
| 4 | 0→1, 1→1 | - | [5] | [4] |
| 5 | 2→0, 0→0 | 2, 0 | [2,0] | [4,5] |
| 2 | 3→0 | 3 | [0,3] | [4,5,2] |
| 0 | - | - | [3] | [4,5,2,0] |
| 3 | 1→0 | 1 | [1] | [4,5,2,0,3] |
| 1 | - | - | [] | [4,5,2,0,3,1] |

## Complexity

- **Time:** O(V + E), each vertex is queued once and each edge decrements one in-degree.
- **Space:** O(V), in-degree array, queue and output.

## Edge Cases

- Multiple valid answers: any order satisfying all edges is accepted.
- Isolated vertices: in-degree 0, they appear at any point.
- Graph with a cycle: Kahn's outputs fewer than `V` nodes; report "impossible".

## Tips & Tricks

- Keywords: "dependencies", "prerequisites", "build order", "tasks before other tasks" mean topo sort.
- Kahn's (BFS) is easier to get right and also detects cycles; DFS needs the reversed post-order.
- Use a min-heap instead of a queue for the **lexicographically smallest** order.
- Common mistake: pushing in DFS **pre-order** (on entry), which is wrong; it must be on exit.

## Interview Follow-ups

- Course Schedule I/II (cycle check / return the order).
- Alien Dictionary: build edges from adjacent words, then topo sort.
- Longest path in a DAG: relax edges in topological order.
- Parallel Courses: number of BFS levels = minimum semesters.
