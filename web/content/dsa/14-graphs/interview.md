---
title: Graphs – Interview Questions
type: interview
---

## Conceptual Questions

### Q1. Adjacency list vs adjacency matrix — when do you use each?

List: O(V + E) space, iterate neighbours in O(deg) — best for sparse graphs (almost all interview
problems). Matrix: O(V²) space, O(1) edge lookup — good for dense graphs, small V, or Floyd-Warshall.

### Q2. BFS vs DFS — differences and use cases?

BFS uses a queue and explores by distance layers → **shortest paths in unweighted graphs**, level
problems, multi-source spread. DFS uses recursion/stack and goes deep first → components, cycle
detection, topological sort, path enumeration/backtracking. Both are O(V + E).

### Q3. Why does BFS find shortest paths in unweighted graphs but not weighted ones?

BFS visits vertices in non-decreasing order of **edge count**. With weights, a path with more edges
may be cheaper, so the first discovery isn't necessarily optimal — you need Dijkstra (or 0-1 BFS for
0/1 weights).

### Q4. How do you detect a cycle in an undirected vs a directed graph?

Undirected: DFS and find a visited neighbour that isn't the parent, or Union-Find (an edge whose
endpoints are already in the same set). Directed: DFS with three colours (an edge to a "gray"
on-stack node is a back edge), or Kahn's algorithm (if fewer than V nodes get processed, a cycle exists).

### Q5. What is topological sort and when does it exist?

A linear ordering of vertices such that every directed edge u → v has u before v. It exists iff the
graph is a **DAG**. Algorithms: Kahn (repeatedly remove in-degree-0 nodes) or reverse DFS postorder.
Both O(V + E). Orders are usually not unique.

### Q6. Explain Dijkstra's algorithm and its complexity.

Keep tentative distances; repeatedly extract the unfinalized vertex with the smallest distance
(min-heap) and relax its outgoing edges. With a binary heap: O((V + E) log V). It's greedy and
correct only for **non-negative** weights.

### Q7. Why does Dijkstra fail with negative edges? What do you use instead?

Once a vertex is popped, Dijkstra assumes its distance is final; a later negative edge could reduce
it. Use **Bellman-Ford** (O(V·E)), which relaxes all edges V − 1 times and can detect negative cycles
with one extra pass.

### Q8. What is Union-Find and what are its optimizations?

A structure maintaining disjoint sets with `find(x)` (representative) and `union(a, b)`.
**Path compression** (point nodes directly at the root during find) and **union by rank/size**
(attach the smaller tree under the larger) make operations amortized O(α(n)) ≈ O(1).

### Q9. What is a minimum spanning tree? Compare Kruskal and Prim.

A subset of V − 1 edges connecting all vertices with minimum total weight (connected, undirected,
weighted graph). **Kruskal**: sort edges, add if it joins different components (DSU) — O(E log E),
great for sparse/edge-list input. **Prim**: grow from a vertex using a min-heap of crossing edges —
O(E log V), or O(V²) with an array for dense graphs.

### Q10. How do you find the shortest path when edge weights are only 0 or 1?

**0-1 BFS** with a deque: when relaxing a 0-weight edge push the node to the **front**, a 1-weight
edge to the **back**. O(V + E) — faster than Dijkstra.

### Q11. How do you count connected components?

Loop over all vertices; each time you find an unvisited one, run BFS/DFS from it and increment the
counter. Or union all edges in a DSU and count distinct roots. O(V + E).

### Q12. What is a bipartite graph and how do you check it?

A graph whose vertices can be split into two sets with every edge crossing between them (2-colourable,
no odd cycle). BFS/DFS colouring: assign alternating colours; a conflict on an edge means not bipartite.

## Coding Questions Asked Frequently

| Problem | Companies | Key idea |
|---|---|---|
| Number of Islands | Amazon, Meta, Google, Microsoft | Grid DFS/BFS flood fill |
| Course Schedule I / II | Amazon, Meta, Google, Uber | Topological sort / cycle detection |
| Clone Graph | Meta, Google, Amazon | BFS/DFS + old→new hashmap |
| Rotting Oranges | Amazon, Microsoft, Meta | Multi-source BFS |
| Network Delay Time | Google, Amazon | Dijkstra, max of distances |
| Word Ladder | Amazon, Meta, Google, LinkedIn | BFS on implicit word graph |
| Cheapest Flights Within K Stops | Amazon, Airbnb, Google | Bellman-Ford with K+1 rounds |
| Redundant Connection / Number of Provinces | Google, Amazon | Union-Find |
| Pacific Atlantic Water Flow | Google, Amazon | Reverse DFS from oceans |
| Alien Dictionary | Meta, Airbnb, Google | Build edges from adjacent words + topo sort |
| Min Cost to Connect All Points | Amazon, Microsoft | MST (Prim/Kruskal) |

## How to Talk Through It

- **Say what the nodes and edges are** before anything else: "Each course is a node; a prerequisite
  pair is a directed edge." For grids: "each cell is a node with up to 4 neighbours."
- **Classify the graph**: directed or undirected? weighted? negative weights? connected? cyclic?
  The answers pick the algorithm (use the decision tree in the topic README).
- **Name the algorithm and justify it**: "Weights are non-negative and I need single-source shortest
  paths, so Dijkstra with a min-heap."
- **State complexity in V and E** (and R×C for grids).
- **Mention visited handling** explicitly — when you mark (on push for BFS) and why.
- **Edge cases**: disconnected graphs, self-loops, duplicate edges, 1-indexed nodes, unreachable
  targets (return -1), empty grid.
- If recursion depth could be large (big grids), offer BFS or an explicit stack.
