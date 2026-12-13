---
title: DFS Traversal of a Graph
slug: dfs-traversal
difficulty: Easy
order: 2
patterns: [graph, dfs, recursion, stack]
companies: [Amazon, Microsoft, Flipkart, Samsung]
leetcode: https://www.geeksforgeeks.org/problems/depth-first-traversal-for-a-graph/1
visualizer: dfs-graph
---

## Problem

Given a connected undirected graph with `V` vertices as an adjacency list `adj`, return its
**Depth-First Search** order starting from vertex `0`, visiting neighbours in the order they appear
in `adj[u]`.

Extension practised in the solution: count **connected components** of a possibly disconnected graph.

## Examples

```text
Input:  adj = [[2,3,1], [0], [0,4], [0], [2]]

            0
          / | \
         2  3  1
         |
         4

Output: [0, 2, 4, 3, 1]
Explanation: 0 -> first neighbour 2 -> its first unvisited neighbour 4 -> dead end, back to 2,
             back to 0 -> next neighbour 3 -> back -> next neighbour 1.
```

```text
Input:  adj = [[1,2], [0,2,3], [0,1,3], [1,2]]     (edges 0-1, 0-2, 1-2, 1-3, 2-3)

         0 ----- 1
         |     / |
         |   /   |
         2 ----- 3

Output: [0, 1, 2, 3]
Explanation: 0 -> 1 -> 2 (1's first unvisited) -> 3 (2's first unvisited).
```

```text
Input:  V = 5, edges = [[0,1],[2,3]]   (vertex 4 isolated)
Output: components = 3   ({0,1}, {2,3}, {4})
```

## Constraints

- `1 <= V, E <= 10^4`
- Undirected graph; for the traversal it's connected.

## Intuition

DFS is how you'd explore a **maze**: keep walking forward through any unexplored corridor; when you
hit a dead end, **backtrack** to the last junction that still has an unexplored corridor.

"Go back to the most recent junction" = LIFO → a **stack**, and recursion gives us that stack for free
(the call stack).

```text
call stack while visiting 4:   dfs(0) -> dfs(2) -> dfs(4)
4 has no unvisited neighbours -> return to dfs(2) -> nothing left -> return to dfs(0)
dfs(0) continues with neighbour 3, then 1
```

Like BFS, we need a `visited` array because graphs have cycles.

## Approach 1: Brute Force

Enumerate paths naively: from each node, recursively try every neighbour **without** a global
visited set (only avoiding nodes on the current path). This explores every simple path —
**exponential** time on dense graphs. The global `visited` array is what makes DFS linear.

## Approach 2: Optimal

Recursive DFS:

1. `dfs(u)`: mark `visited[u] = true`, append `u` to the order.
2. For each neighbour `v` of `u` in order: if not visited, call `dfs(v)`.
3. Start with `dfs(0)`.

Iterative DFS (no recursion-depth risk): push `0` onto a stack; pop `u`; if already visited, skip;
else visit it and push its neighbours in **reverse** order (so the first neighbour is popped first).

Connected components: for every vertex `s`, if not visited → `dfs(s)` and `components++`.

## Dry Run

Example 1: `adj = [[2,3,1],[0],[0,4],[0],[2]]`

| step | action | call stack | visited order |
|---|---|---|---|
| 1 | dfs(0) | 0 | 0 |
| 2 | 0 → 2 unvisited → dfs(2) | 0 2 | 0 2 |
| 3 | 2 → 0 seen; 2 → 4 → dfs(4) | 0 2 4 | 0 2 4 |
| 4 | 4 → 2 seen; return | 0 2 | |
| 5 | 2 done; return | 0 | |
| 6 | 0 → 3 → dfs(3) | 0 3 | 0 2 4 3 |
| 7 | 3 → 0 seen; return | 0 | |
| 8 | 0 → 1 → dfs(1) | 0 1 | 0 2 4 3 1 |
| 9 | return, return | — | **[0, 2, 4, 3, 1]** |

## Complexity

- **Time: O(V + E)** — each vertex visited once, each adjacency list scanned once.
- **Space: O(V)** — visited array + recursion stack (up to V deep for a path-shaped graph).

## Edge Cases

- Isolated vertices → separate components; the traversal from 0 won't reach them.
- Path-shaped graph with 10^5 nodes → recursion depth 10^5 may overflow the default stack; use the
  iterative version.
- Self-loops and duplicate edges → handled by `visited`.
- The iterative version's order matches the recursive one only if neighbours are pushed in reverse
  and the visited check happens on **pop**.

## Follow-ups & Interview Tips

- DFS is the backbone of: **cycle detection**, **topological sort**, **connected components**,
  **bridges/articulation points** (Tarjan), **flood fill**, and **backtracking**.
- Directed graph cycle detection needs **3 states** (unvisited / in-progress / done), not just a boolean.
- Know the difference between **pre-order** (when you enter a node) and **post-order** (when you
  leave it) in graph DFS — post-order reversed is a topological order.
- Ask whether recursion is acceptable for the input size.

## Related Problems

- [Number of Provinces](https://leetcode.com/problems/number-of-provinces/)
- [Number of Islands](https://leetcode.com/problems/number-of-islands/)
- [Keys and Rooms](https://leetcode.com/problems/keys-and-rooms/)
- [All Paths From Source to Target](https://leetcode.com/problems/all-paths-from-source-to-target/)
- [GFG – Connected Components in an Undirected Graph](https://www.geeksforgeeks.org/problems/connected-components-in-an-undirected-graph/1)
