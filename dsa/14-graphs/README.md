---
title: Graphs
slug: graphs
order: 14
week: "Week 11-12"
summary: Nodes connected by edges — representations, BFS/DFS, topological sort, shortest paths (Dijkstra, Bellman-Ford), Union-Find and minimum spanning trees, with ready-to-use C++ templates.
---

## What & Why

A **graph** is a set of **vertices** (nodes) connected by **edges**. Trees and linked lists are
special graphs — a graph simply drops their restrictions: any node can connect to any other, there
can be cycles, and the graph may be split into separate pieces.

Graphs model almost every "network" in the real world:

| Real world | Vertices | Edges |
|---|---|---|
| Google Maps | intersections | roads (weighted by distance/time) |
| Social networks | people | friendships (undirected) / follows (directed) |
| Course prerequisites, build systems | tasks | "must happen before" (directed, acyclic) |
| The internet | routers | links (weighted by latency) |
| Grids / mazes / images | cells | moves to neighbours |

Once you can **recognise** a problem as a graph, a handful of algorithms — BFS, DFS, topological
sort, Dijkstra, Union-Find, MST — solve the vast majority of interview questions.

## Core Concepts

### Terminology

```text
 Undirected                         Directed (digraph)              Weighted
    0 ----- 1                          0 ----> 1                       0 --4-- 1
    |     / |                          |       |                       |     / |
    |   /   |                          v       v                       1   2   5
    | /     |                          2 ----> 3                       | /     |
    2 ----- 3                                                          2 --8-- 3
```

| Term | Meaning |
|---|---|
| V, E | number of vertices, number of edges |
| Degree | edges touching a vertex (directed: **in-degree** / **out-degree**) |
| Path | sequence of vertices connected by edges |
| Cycle | path that starts and ends at the same vertex |
| Connected component | maximal set of vertices mutually reachable (undirected) |
| DAG | Directed Acyclic Graph — has a topological order |
| Sparse / dense | E ≈ V vs E ≈ V² |
| Tree | connected, acyclic, exactly V − 1 edges |

### Representations

Example (undirected): edges `0-1, 0-2, 1-2, 1-3, 2-3`

**1. Adjacency list** — for each vertex, the list of its neighbours. The default choice.

```text
0: [1, 2]
1: [0, 2, 3]
2: [0, 1, 3]
3: [1, 2]
```

```cpp
int V = 4;
vector<vector<int>> adj(V);
for (auto& e : edges) {               // e = {u, v}
    adj[e[0]].push_back(e[1]);
    adj[e[1]].push_back(e[0]);        // omit this line for a directed graph
}
// weighted: vector<vector<pair<int,int>>> adj(V);  adj[u].push_back({v, w});
```

**2. Adjacency matrix** — `mat[u][v] = 1` (or the weight) if there is an edge.

```text
     0 1 2 3
  0 [0 1 1 0]
  1 [1 0 1 1]
  2 [1 1 0 1]
  3 [0 1 1 0]
```

```cpp
vector<vector<int>> mat(V, vector<int>(V, 0));
for (auto& e : edges) mat[e[0]][e[1]] = mat[e[1]][e[0]] = 1;
```

**3. Edge list** — just `vector<array<int,3>> {u, v, w}`. Used by Kruskal and Bellman-Ford.

**4. Implicit graph** — a grid: cell `(r, c)` has neighbours `(r±1, c)`, `(r, c±1)`. No need to
build anything; generate neighbours with direction arrays.

```cpp
int dr[] = {-1, 1, 0, 0}, dc[] = {0, 0, -1, 1};
```

| | Adjacency list | Adjacency matrix |
|---|---|---|
| Space | O(V + E) | O(V²) |
| Check edge u–v | O(deg(u)) | **O(1)** |
| Iterate neighbours of u | **O(deg(u))** | O(V) |
| Best for | sparse graphs (most problems) | dense graphs, V ≤ ~1000, Floyd-Warshall |

## Operations & Complexity

| Algorithm | Time | Space | Use for |
|---|---|---|---|
| BFS | O(V + E) | O(V) | shortest path in **unweighted** graphs, levels |
| DFS | O(V + E) | O(V) | reachability, components, cycles, topo sort |
| Topological sort (Kahn / DFS) | O(V + E) | O(V) | ordering tasks in a DAG, cycle detection |
| Dijkstra (binary heap) | O((V + E) log V) | O(V + E) | shortest path, **non-negative** weights |
| Bellman-Ford | O(V · E) | O(V) | shortest path with **negative** weights, detect negative cycles |
| 0-1 BFS (deque) | O(V + E) | O(V) | weights only 0 or 1 |
| Floyd-Warshall | O(V³) | O(V²) | all-pairs shortest paths, small V |
| Union-Find (DSU) | ~O(α(n)) per op | O(V) | dynamic connectivity, Kruskal, cycle in undirected graph |
| Kruskal MST | O(E log E) | O(V + E) | minimum spanning tree (edge list) |
| Prim MST (heap) | O(E log V) | O(V + E) | minimum spanning tree (adjacency list) |

## Patterns & Templates

### Pattern 1: BFS — shortest path in an unweighted graph

**When to use:** "minimum number of steps/moves/edges", level-by-level spreading (rotting oranges),
multi-source distance. BFS explores in rings of increasing distance, so the **first time** a node
is reached is via a shortest path.

```cpp
vector<int> bfs(int src, const vector<vector<int>>& adj) {
    vector<int> dist(adj.size(), -1);        // -1 = unvisited
    queue<int> q;
    dist[src] = 0; q.push(src);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int v : adj[u])
            if (dist[v] == -1) {             // mark when PUSHING, not when popping
                dist[v] = dist[u] + 1;
                q.push(v);
            }
    }
    return dist;
}
```

Worked example on the graph above from 0: `dist = [0, 1, 1, 2]`.

### Pattern 2: DFS — explore everything reachable

**When to use:** connected components, flood fill (islands), path existence, cycle detection,
backtracking over paths, topological sort.

```cpp
void dfs(int u, const vector<vector<int>>& adj, vector<bool>& vis) {
    vis[u] = true;
    for (int v : adj[u]) if (!vis[v]) dfs(v, adj, vis);
}

int countComponents(int V, const vector<vector<int>>& adj) {
    vector<bool> vis(V, false);
    int comps = 0;
    for (int u = 0; u < V; u++) if (!vis[u]) { dfs(u, adj, vis); comps++; }
    return comps;
}
```

**Cycle detection:**
- *Undirected*: during DFS, seeing a visited neighbour that is **not your parent** → cycle.
- *Directed*: use 3 colours — 0 = unvisited, 1 = on the current DFS path, 2 = finished. An edge to a
  node with colour **1** (a "back edge") → cycle.

```cpp
bool hasCycleDirected(int u, const vector<vector<int>>& adj, vector<int>& color) {
    color[u] = 1;                                         // on current path
    for (int v : adj[u]) {
        if (color[v] == 1) return true;                   // back edge
        if (color[v] == 0 && hasCycleDirected(v, adj, color)) return true;
    }
    color[u] = 2;                                         // fully explored
    return false;
}
```

### Pattern 3: Grid as a graph

```cpp
void floodFill(vector<vector<char>>& g, int r, int c) {
    if (r < 0 || c < 0 || r >= (int)g.size() || c >= (int)g[0].size() || g[r][c] != '1') return;
    g[r][c] = '0';                                         // mark visited by sinking it
    floodFill(g, r + 1, c); floodFill(g, r - 1, c);
    floodFill(g, r, c + 1); floodFill(g, r, c - 1);
}
```

### Pattern 4: Topological sort (DAGs)

**When to use:** "prerequisites", "build order", "can all tasks be finished", "alien dictionary".
A topological order lists vertices so every edge `u → v` has `u` before `v`. It exists **iff the
graph has no directed cycle**.

```text
   0 ---> 1 ---> 3          one valid order: 0 2 1 3   (also 0 1 2 3)
   |             ^
   +----> 2 -----+
```

**Kahn's algorithm (BFS on in-degrees):** repeatedly take a vertex with in-degree 0.

```cpp
vector<int> topoKahn(int V, const vector<vector<int>>& adj) {
    vector<int> indeg(V, 0), order;
    for (int u = 0; u < V; u++) for (int v : adj[u]) indeg[v]++;
    queue<int> q;
    for (int u = 0; u < V; u++) if (indeg[u] == 0) q.push(u);   // no prerequisites
    while (!q.empty()) {
        int u = q.front(); q.pop();
        order.push_back(u);
        for (int v : adj[u]) if (--indeg[v] == 0) q.push(v);    // last prerequisite done
    }
    if ((int)order.size() < V) return {};                       // cycle: some nodes never freed
    return order;
}
```

**DFS-based:** a vertex is added to the order **after** all its descendants finish (postorder);
reverse the postorder at the end.

```cpp
void topoDfs(int u, const vector<vector<int>>& adj, vector<bool>& vis, vector<int>& post) {
    vis[u] = true;
    for (int v : adj[u]) if (!vis[v]) topoDfs(v, adj, vis, post);
    post.push_back(u);                       // all of u's dependents are already in 'post'
}
// for each unvisited u: topoDfs(u,...);  reverse(post) = topological order
// (combine with 3-colour check if the input may contain a cycle)
```

### Pattern 5: Dijkstra — shortest paths with non-negative weights

**When to use:** weighted graph, all weights ≥ 0, "minimum cost/time/distance".
Greedy: always finalize the unvisited vertex with the smallest known distance (min-heap).

```cpp
vector<long long> dijkstra(int src, const vector<vector<pair<int,int>>>& adj) {
    const long long INF = LLONG_MAX;
    vector<long long> dist(adj.size(), INF);
    priority_queue<pair<long long,int>, vector<pair<long long,int>>, greater<>> pq; // (dist, node)
    dist[src] = 0; pq.push({0, src});
    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        if (d > dist[u]) continue;                   // stale entry (lazy deletion)
        for (auto [v, w] : adj[u])
            if (dist[u] + w < dist[v]) {             // relax edge u -> v
                dist[v] = dist[u] + w;
                pq.push({dist[v], v});
            }
    }
    return dist;
}
```

```text
      (1)       (2)       (1)
   0 -----> 1 -----> 2 -----> 3          src = 0
   |                 ^
   +-----------------+                   dist: 0:0  1:1  2:3  3:4
           (4)                           (0->1->2 costs 3, beating the direct edge 0->2 = 4)
```

| pop (d, u) | relaxations | dist after |
|---|---|---|
| (0, 0) | 1 → 1, 2 → 4 | [0, 1, 4, ∞] |
| (1, 1) | 2 → min(4, 1+2) = 3 | [0, 1, 3, ∞] |
| (3, 2) | 3 → 4 | [0, 1, 3, 4] |
| (4, 2) | stale (4 > 3) → skip | |
| (4, 3) | — | [0, 1, 3, 4] |

Why negative weights break it: a finalized vertex could later be improved through a negative edge,
but Dijkstra never revisits finalized vertices.

### Pattern 6: Bellman-Ford — negative weights & negative cycles

**When to use:** negative edge weights, detect negative cycles, or "shortest path with at most K
edges" (LC 787 Cheapest Flights). Relax **every edge** V − 1 times; any improvement on a V-th pass
means a negative cycle.

```cpp
// edges: {u, v, w}; returns empty vector if a negative cycle is reachable
vector<long long> bellmanFord(int V, int src, const vector<array<int,3>>& edges) {
    const long long INF = LLONG_MAX / 4;
    vector<long long> dist(V, INF);
    dist[src] = 0;
    for (int i = 0; i < V - 1; i++)                    // a shortest path has <= V-1 edges
        for (auto& [u, v, w] : edges)
            if (dist[u] != INF && dist[u] + w < dist[v]) dist[v] = dist[u] + w;
    for (auto& [u, v, w] : edges)                      // one more pass: still improving?
        if (dist[u] != INF && dist[u] + w < dist[v]) return {};   // negative cycle
    return dist;
}
```

### Pattern 7: Union-Find (Disjoint Set Union)

**When to use:** "are x and y connected?" while edges are being **added**, counting components,
detecting a cycle in an undirected graph, Kruskal's MST, accounts merge, redundant connection.

```cpp
struct DSU {
    vector<int> parent, sz;
    DSU(int n) : parent(n), sz(n, 1) { iota(parent.begin(), parent.end(), 0); }
    int find(int x) {                                  // path compression
        return parent[x] == x ? x : parent[x] = find(parent[x]);
    }
    bool unite(int a, int b) {                         // union by size
        a = find(a); b = find(b);
        if (a == b) return false;                      // already connected -> edge forms a cycle
        if (sz[a] < sz[b]) swap(a, b);
        parent[b] = a; sz[a] += sz[b];
        return true;
    }
};
```

```text
unite(0,1), unite(2,3), unite(1,3):

  0      2           0              0
  |      |    -->    |  \     find(3) compresses 3 to point straight at 0
  1      3           1   2
                          \
                           3
```

With both optimizations each operation is amortized **O(α(n))** — effectively constant.

### Pattern 8: Minimum Spanning Tree (Kruskal & Prim)

An **MST** connects all V vertices of a connected, undirected, weighted graph using V − 1 edges
with minimum total weight (e.g., cheapest way to lay cable between cities).

```text
 Graph (edges 0-1:1, 1-2:2, 0-2:3, 0-3:4, 3-2:5)        MST (total 1 + 2 + 4 = 7)

        0 --1-- 1                                          0 --1-- 1
        | \     |                                          |       |
        4   3   2                                          4       2
        |     \ |                                          |       |
        3 --5-- 2                                          3       2
```

Kruskal on it: take 0-1 (1) ✔, take 1-2 (2) ✔, 0-2 (3) would close the cycle 0-1-2 ✘, take 0-3 (4) ✔
→ V − 1 = 3 edges, stop.

**Kruskal** — sort edges by weight, add each edge if it joins two different components (DSU):

```cpp
long long kruskal(int V, vector<array<int,3>> edges) {      // {w, u, v}
    sort(edges.begin(), edges.end());
    DSU dsu(V);
    long long total = 0; int used = 0;
    for (auto& [w, u, v] : edges)
        if (dsu.unite(u, v)) { total += w; if (++used == V - 1) break; }
    return used == V - 1 ? total : -1;                       // -1: graph not connected
}
```

**Prim** — grow one tree from a start vertex, always adding the cheapest edge leaving the tree (heap):

```cpp
long long prim(int V, const vector<vector<pair<int,int>>>& adj) {   // adj[u] = {v, w}
    vector<bool> inTree(V, false);
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<>> pq;   // (w, v)
    pq.push({0, 0});
    long long total = 0; int added = 0;
    while (!pq.empty() && added < V) {
        auto [w, u] = pq.top(); pq.pop();
        if (inTree[u]) continue;                 // stale
        inTree[u] = true; total += w; added++;
        for (auto [v, wt] : adj[u]) if (!inTree[v]) pq.push({wt, v});
    }
    return added == V ? total : -1;
}
```

Kruskal shines with an edge list / sparse graphs; Prim with adjacency lists / dense graphs.

### Choosing the algorithm

```text
Need shortest path?
 ├─ unweighted ............................ BFS
 ├─ weights 0/1 ........................... 0-1 BFS (deque)
 ├─ non-negative weights .................. Dijkstra
 ├─ negative weights / at most K edges .... Bellman-Ford
 └─ all pairs, V <= ~400 .................. Floyd-Warshall
Need an order respecting dependencies? .... Topological sort (Kahn or DFS)
Need connectivity while adding edges? ..... Union-Find
Need cheapest way to connect everything? .. MST (Kruskal / Prim)
Need to explore / count regions? .......... DFS or BFS flood fill
```

## Common Pitfalls

- **Marking visited too late in BFS** (on pop instead of on push) → the same node gets queued many
  times → TLE or wrong distances.
- Forgetting the graph may be **disconnected** → loop over all vertices and start a BFS/DFS from
  each unvisited one.
- Adding both directions for a **directed** graph (or only one for an undirected graph).
- Recursion depth: DFS on a 10^5-node path or a 1000×1000 grid can overflow the stack → use an
  explicit stack or BFS.
- Dijkstra with **negative weights** → wrong answers. Use Bellman-Ford.
- Dijkstra without the `if (d > dist[u]) continue;` check → still correct but much slower.
- `INF + w` overflow → check `dist[u] != INF` first, or use `LLONG_MAX / 4`.
- 1-indexed input (`n` nodes labelled `1..n`) → allocate `n + 1`.
- Undirected cycle detection: the edge back to the **parent** is not a cycle.
- In grids, check bounds **before** indexing, and don't forget to mark the starting cell.

## Problems in this Topic

- [01 · BFS Traversal of a Graph](./problems/01-bfs-traversal/) — queue, mark visited on push.
- [02 · DFS Traversal of a Graph](./problems/02-dfs-traversal/) — recursion (or explicit stack) going deep first.
- [03 · Number of Islands](./problems/03-number-of-islands/) — count flood fills on a grid.
- [04 · Course Schedule](./problems/04-course-schedule/) — cycle detection via Kahn's topological sort.
- [05 · Network Delay Time](./problems/05-network-delay-time/) — Dijkstra; answer is the max shortest distance.
- [06 · Clone Graph](./problems/06-clone-graph/) — BFS/DFS with an original → copy hashmap.

## Checklist

- [ ] I can build adjacency lists (directed, undirected, weighted) from an edge list and explain list vs matrix.
- [ ] I can write BFS with distances and explain why it gives shortest paths in unweighted graphs.
- [ ] I can write recursive and iterative DFS and count connected components.
- [ ] I can detect cycles in undirected (parent check / DSU) and directed (3 colours / Kahn) graphs.
- [ ] I can produce a topological order with both Kahn's algorithm and DFS postorder.
- [ ] I can implement Dijkstra with a min-heap and explain why negative weights break it.
- [ ] I can implement Bellman-Ford and detect a negative cycle.
- [ ] I can implement Union-Find with path compression + union by size.
- [ ] I can find an MST with Kruskal and with Prim and compare them.
- [ ] I can model grid problems as implicit graphs with direction arrays.
