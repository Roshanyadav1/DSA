---
title: Graphs – Tips & Tricks
type: tips
---

## Tips & Tricks

1. **Model it first.** What are the nodes? What are the edges? Directed or undirected? Weighted? Grids are graphs too.
2. **BFS for fewest steps.** BFS gives shortest paths in unweighted graphs. Mark nodes visited **when you enqueue them**, not when you dequeue.
3. **DFS for exploring.** Use DFS for connected components, flood fill, cycle detection and topological order.
4. **Grid directions.** `int dr[] = {1,-1,0,0}, dc[] = {0,0,1,-1};` plus a bounds check.
5. **Prerequisites/order → topological sort.** Kahn's algorithm: repeatedly take nodes with in-degree 0. If some nodes are never processed, there's a cycle.
6. **Weighted shortest path → Dijkstra.** Use a min-heap. Skip stale entries with `if (d > dist[u]) continue;`. No negative weights.
7. **Union-Find.** Use it for dynamic connectivity and Kruskal's algorithm. Always add path compression and union by rank.

> 💡 See also: [General problem-solving tips](../../guides/TIPS_AND_TRICKS.md)
