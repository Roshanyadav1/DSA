---
title: "Detect cycle in undirected graph"
number: 178
slug: 178-detect-cycle-in-undirected-graph
level: Basic
difficulty: Medium
patterns: [dfs, bfs, union-find]
link: https://www.geeksforgeeks.org/problems/detect-cycle-in-an-undirected-graph/1
---

## Problem

Given an undirected graph with `V` vertices (`0..V-1`) as an adjacency list, return `true` if it
contains at least one cycle, otherwise `false`. The graph may be disconnected.

- **Input:** `V`, `adj`
- **Output:** `bool`

## Example

```text
Input:  V = 5, edges = 0-1, 1-2, 2-3, 3-1, 3-4
        0 - 1 - 2
            |   |
            +-- 3 - 4
Output: true      (cycle 1-2-3-1)

Input:  V = 4, edges = 0-1, 1-2, 2-3      (a path)
Output: false
```

## Approach

In an undirected graph every edge is seen twice (`u->v` and `v->u`), so going back to the node we
just came from is **not** a cycle. A cycle exists exactly when DFS meets an already visited node
that is **not its parent**: there is a second path to it.

Brute force: for each edge, remove it and check if its endpoints are still connected, O(E·(V+E)).

Optimal (DFS with parent):

1. `visited` array; for every unvisited vertex `s`, call `dfs(s, -1)`.
2. `dfs(u, parent)`: mark `u`; for each neighbour `v`:
   - if `v` not visited and `dfs(v, u)` returns true, return true;
   - else if `v` is visited and `v != parent`, return true (back edge).
3. Return false if no component reports a cycle.

Alternative: Union-Find. For each edge `(u, v)`, if `find(u) == find(v)` they were already connected,
so the edge closes a cycle; else `unite(u, v)`.

## Dry Run

Example 1, `dfs(0, -1)`:

| Call | Neighbour checked | State | Result |
|---|---|---|---|
| dfs(0,-1) | 1 | unvisited, recurse | |
| dfs(1,0) | 0 | parent, skip | |
| dfs(1,0) | 2 | unvisited, recurse | |
| dfs(2,1) | 3 | unvisited, recurse | |
| dfs(3,2) | 1 | visited and not parent 2 | **cycle** |

## Complexity

- **Time:** O(V + E), standard DFS over all components.
- **Space:** O(V), visited array and recursion stack.

## Edge Cases

- Disconnected graph: the cycle might be in any component, so loop over all vertices.
- Self-loop `u-u`: counts as a cycle (neighbour `u` is visited and is not the parent).
- Parallel edges `u-v` twice: a real cycle of length 2; the plain parent check misses it (track the edge id if this matters).
- No edges: no cycle.

## Tips & Tricks

- Undirected = **parent check**; directed = **recursion-stack check**. Don't mix them up.
- A connected undirected graph with `E >= V` must have a cycle (a tree has exactly `V-1` edges).
- Union-Find is the cleanest when you are given an edge list rather than an adjacency list.
- Common bug: forgetting to start DFS from every vertex in a disconnected graph.

## Interview Follow-ups

- Return the actual cycle (store parents, walk back from the meeting point).
- Redundant Connection (LC 684): find the edge that creates the cycle, use Union-Find.
- Graph Valid Tree (LC 261): connected and no cycle.
