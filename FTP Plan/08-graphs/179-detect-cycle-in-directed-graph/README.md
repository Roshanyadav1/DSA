---
title: "Detect cycle in directed graph"
number: 179
slug: 179-detect-cycle-in-directed-graph
level: Basic
difficulty: Medium
patterns: [dfs, topological-sort]
link: https://www.geeksforgeeks.org/problems/detect-cycle-in-a-directed-graph/1
---

## Problem

Given a directed graph with `V` vertices (`0..V-1`) as an adjacency list, return `true` if it
contains a directed cycle, otherwise `false`.

- **Input:** `V`, `adj` where `adj[u]` lists the targets of edges `u -> v`
- **Output:** `bool`

## Example

```text
Input:  V = 4, edges = 0->1, 1->2, 2->3, 3->1
Output: true      (1 -> 2 -> 3 -> 1)

Input:  V = 4, edges = 0->1, 0->2, 1->3, 2->3
Output: false     (3 is reached twice, but there is no way back)
```

## Approach

In a directed graph, reaching an already visited node is **not** enough: in the second example, `3`
is reached from both `1` and `2` without any cycle. A cycle exists only when DFS reaches a node that
is still **on the current recursion path** (a back edge to an ancestor).

Use three colours: `0` = unvisited, `1` = on the current path, `2` = fully finished.

1. For every unvisited vertex, run `dfs(u)`.
2. `dfs(u)`: set `color[u] = 1`. For each `v` in `adj[u]`:
   - `color[v] == 1` means back edge, so return true;
   - `color[v] == 0` and `dfs(v)` is true, return true.
3. Set `color[u] = 2` (leaving the path) and return false.

Alternative (Kahn's BFS): compute in-degrees, repeatedly remove zero in-degree nodes. If fewer than `V`
nodes get removed, the rest are stuck in a cycle.

## Dry Run

Example 1:

| Call | color after entering | Neighbour | Action |
|---|---|---|---|
| dfs(0) | 0:1 | 1 | unvisited, recurse |
| dfs(1) | 1:1 | 2 | unvisited, recurse |
| dfs(2) | 2:1 | 3 | unvisited, recurse |
| dfs(3) | 3:1 | 1 | color 1 (on path), **cycle** |

## Complexity

- **Time:** O(V + E), each vertex and edge is processed once.
- **Space:** O(V), colour array and recursion stack.

## Edge Cases

- Self-loop `u -> u`: `color[u] == 1` when we see it, so a cycle.
- Disconnected graph: start DFS from every unvisited vertex.
- Two paths converging on one node (diamond): no cycle; the colour-2 state handles it.

## Tips & Tricks

- The key difference from undirected: **visited** is not enough, you need **on-stack** (colour 1).
- "Can all tasks be finished given dependencies?" is this problem in disguise (Course Schedule).
- Kahn's algorithm gives the cycle check and a topological order at the same time.
- Common bug: forgetting to reset `color[u]` to 2 on exit, which turns diamonds into false cycles.

## Interview Follow-ups

- Return a topological order if no cycle exists (Course Schedule II).
- Find Eventual Safe States (LC 802): nodes that can't reach a cycle.
- Print the nodes forming the cycle.
