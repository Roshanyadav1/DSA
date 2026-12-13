---
title: "Bipartite graph check"
number: 193
slug: 193-bipartite-graph-check
level: Intermediate
difficulty: Medium
patterns: [bfs, graph-coloring]
link: https://leetcode.com/problems/is-graph-bipartite/
---

## Problem

Given an undirected graph as an adjacency list `graph` (`graph[u]` lists the neighbours of `u`),
return `true` if its vertices can be split into two sets so that **every edge goes between the two
sets** (no edge inside a set). The graph may be disconnected.

- **Input:** `vector<vector<int>> graph`
- **Output:** `bool`

## Example

```text
Input:  graph = [[1,3],[0,2],[1,3],[0,2]]      (square 0-1-2-3-0)
Output: true      sets {0,2} and {1,3}

Input:  graph = [[1,2,3],[0,2],[0,1,3],[0,2]]  (contains triangle 0-1-2)
Output: false
```

## Approach

Try to **2-colour** the graph: once a vertex is coloured, all its neighbours are forced to the
opposite colour. BFS propagates these forced choices. A conflict (an edge whose endpoints got the
same colour) means an odd cycle, so the graph is not bipartite.

1. `color[] = -1` (uncoloured).
2. For every uncoloured vertex `s` (handles disconnected parts): `color[s] = 0`, BFS from it.
3. For each edge `u - v`: if `v` is uncoloured, set `color[v] = 1 - color[u]` and push it;
   if `color[v] == color[u]`, return `false`.
4. Return `true`.

## Dry Run

Example 2, start at 0:

| Pop | Neighbour | Action | colors (0..3) |
|---|---|---|---|
| 0 | 1, 2, 3 | colour all 1 | [0,1,1,1] |
| 1 | 0 | ok (0 vs 1) | |
| 1 | 2 | color[2] == color[1] == 1 | **false** |

## Complexity

- **Time:** O(V + E), BFS over every component.
- **Space:** O(V), colour array and queue.

## Edge Cases

- Disconnected graph: colour each component separately.
- Isolated vertices: trivially fine.
- Self-loop: an edge inside one set, so not bipartite.
- Graph with no edges: bipartite.

## Tips & Tricks

- "Split into two groups with no conflict inside a group" (dislikes, teams) means bipartite check.
- Bipartite ⇔ **no odd-length cycle**. Trees and even cycles are always bipartite.
- DFS colouring works too; Union-Find variant: unite all neighbours of `u`, conflict if `u` joins them.
- Common bug: only BFS from vertex 0 and forgetting other components.

## Interview Follow-ups

- Possible Bipartition (LC 886): build the graph from dislike pairs first.
- Return the two sets, not just yes/no.
- Maximum bipartite matching (Hopcroft-Karp) once you know it is bipartite.
