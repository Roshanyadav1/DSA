---
title: Graphs
slug: graphs
order: 8
summary: Traversals, cycle detection, topological sort, shortest paths, MSTs and advanced DFS (SCC, bridges, Euler paths) on graphs and grids.
---

## Overview

This section trains you to see a problem as **nodes + edges** (explicit lists, grids, word
transformations, board cells) and then pick the right traversal or algorithm. Key patterns:

- **BFS / DFS traversal**: the base templates everything else builds on.
- **Grid flood fill & multi-source BFS**: islands, flood fill, rotten oranges.
- **Cycle detection & topological sort**: parent check (undirected), 3 colours / Kahn's (directed).
- **Shortest paths**: BFS (unweighted), Dijkstra (non-negative), Bellman-Ford (negative), Floyd-Warshall (all pairs).
- **Minimum spanning tree**: Prim (heap) and Kruskal (sort + Union-Find).
- **Union-Find**: components, cycles, Kruskal.
- **Advanced DFS**: Kosaraju SCCs, Tarjan bridges/articulation points, Hierholzer Euler paths, tree post-order.

## Problems

| # | Problem | Level | Difficulty | Pattern | Animated |
|---|---|---|---|---|---|
| 176 | [BFS traversal](./176-bfs-traversal/) | Basic | Easy | bfs | ▶ |
| 177 | [DFS traversal](./177-dfs-traversal/) | Basic | Easy | dfs | ▶ |
| 178 | [Detect cycle in undirected graph](./178-detect-cycle-in-undirected-graph/) | Basic | Medium | dfs, union-find | |
| 179 | [Detect cycle in directed graph](./179-detect-cycle-in-directed-graph/) | Basic | Medium | dfs, topological-sort | |
| 180 | [Topological sorting](./180-topological-sorting/) | Basic | Medium | topological-sort | ▶ |
| 181 | [Number of islands](./181-number-of-islands/) | Basic | Medium | grid-dfs, flood-fill | ▶ |
| 182 | [Flood fill algorithm](./182-flood-fill-algorithm/) | Basic | Easy | flood-fill | ▶ |
| 183 | [Rotten oranges problem](./183-rotten-oranges-problem/) | Basic | Medium | multi-source-bfs | ▶ |
| 184 | [Connected components in graph](./184-connected-components-in-graph/) | Basic | Medium | dfs, union-find | |
| 185 | [Graph representation (adj list, matrix)](./185-graph-representation/) | Basic | Easy | adjacency-list | |
| 186 | [Dijkstra’s algorithm](./186-dijkstras-algorithm/) | Intermediate | Medium | dijkstra | ▶ |
| 187 | [Bellman-Ford algorithm](./187-bellman-ford-algorithm/) | Intermediate | Medium | bellman-ford | |
| 188 | [Floyd-Warshall algorithm](./188-floyd-warshall-algorithm/) | Intermediate | Medium | floyd-warshall | |
| 189 | [Prim’s MST algorithm](./189-prims-mst-algorithm/) | Intermediate | Medium | minimum-spanning-tree | |
| 190 | [Kruskal’s MST algorithm](./190-kruskals-mst-algorithm/) | Intermediate | Medium | minimum-spanning-tree, union-find | |
| 191 | [Clone graph](./191-clone-graph/) | Intermediate | Medium | bfs, hashing | |
| 192 | [Course schedule problem](./192-course-schedule-problem/) | Intermediate | Medium | topological-sort | ▶ |
| 193 | [Bipartite graph check](./193-bipartite-graph-check/) | Intermediate | Medium | graph-coloring | |
| 194 | [Word ladder problem](./194-word-ladder-problem/) | Intermediate | Hard | bfs, implicit-graph | |
| 195 | [Snake and ladder problem](./195-snake-and-ladder-problem/) | Intermediate | Medium | bfs, implicit-graph | |
| 196 | [Strongly connected components (Kosaraju’s)](./196-strongly-connected-components/) | Advanced | Hard | kosaraju | |
| 197 | [Articulation points & Bridges](./197-articulation-points-and-bridges/) | Advanced | Hard | tarjan, low-link | |
| 198 | [Eulerian path and circuit](./198-eulerian-path-and-circuit/) | Advanced | Hard | hierholzer | |
| 199 | [Minimum time to collect all apples in a tree](./199-minimum-time-to-collect-all-apples-in-a-tree/) | Advanced | Medium | tree-dfs | |
| 200 | [Network delay time (Dijkstra variant)](./200-network-delay-time/) | Advanced | Medium | dijkstra | ▶ |

## Study Order & Tips

Suggested order:

1. **Foundations:** 185 → 176 → 177 → 184.
2. **Grids:** 182 → 181 → 183.
3. **Cycles & ordering:** 178 → 179 → 180 → 192.
4. **BFS on implicit graphs:** 193 → 191 → 195 → 194.
5. **Shortest paths:** 186 → 200 → 187 → 188.
6. **MST:** 190 → 189.
7. **Advanced DFS:** 199 → 196 → 197 → 198.

Tips:

- Always ask first: directed or undirected? weighted or not? negative weights? connected? Those answers pick the algorithm.
- Unweighted shortest path = BFS; non-negative weights = Dijkstra; negative = Bellman-Ford; all pairs with small `V` = Floyd-Warshall.
- Mark visited when you **push** in BFS and on **entry** in DFS.
- Undirected cycle = visited neighbour that isn't the parent; directed cycle = neighbour still on the recursion stack.
- Keep a Union-Find template ready (path compression + union by size): it solves components, cycles and Kruskal.
- Grids are graphs: use `dr/dc` arrays, bounds-check first, and mutate cells as the visited marker when allowed.
- Disconnected graphs: loop over every vertex and start a traversal from each unvisited one.
- Recursion depth can hit 1e5 on path-shaped graphs; know the iterative version of DFS.
