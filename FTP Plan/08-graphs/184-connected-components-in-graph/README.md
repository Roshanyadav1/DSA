---
title: "Connected components in graph"
number: 184
slug: 184-connected-components-in-graph
level: Basic
difficulty: Medium
patterns: [dfs, union-find]
link: https://leetcode.com/problems/number-of-provinces/
---

## Problem

Given an undirected graph with `n` vertices (`0..n-1`) and an edge list, return the number of
**connected components** (maximal groups of vertices that can reach each other). LeetCode's
"Number of Provinces" is the same problem with an adjacency matrix.

- **Input:** `n`, `edges` (pairs `u v`)
- **Output:** number of components

## Example

```text
Input:  n = 5, edges = [[0,1],[1,2],[3,4]]
        0 - 1 - 2     3 - 4
Output: 2

Input:  n = 4, edges = []
Output: 4      (every isolated vertex is its own component)
```

## Approach

Starting a DFS from a vertex visits exactly its component. So the number of times we have to
**start a fresh DFS** from an unvisited vertex equals the number of components.

1. Build the adjacency list; `visited` all false; `count = 0`.
2. For each vertex `s`: if not visited, `count++` and DFS/BFS from `s` marking everything reachable.
3. Return `count`.

Union-Find alternative: start with `n` components; every edge that joins two different roots
reduces the count by 1. Great when edges arrive one by one.

## Dry Run

Example 1, DFS version:

| s | visited before? | DFS marks | count |
|---|---|---|---|
| 0 | no | 0, 1, 2 | 1 |
| 1 | yes | - | 1 |
| 2 | yes | - | 1 |
| 3 | no | 3, 4 | 2 |
| 4 | yes | - | 2 |

## Complexity

- **Time:** O(V + E) for DFS; O(E·α(V)) for Union-Find with path compression and union by size.
- **Space:** O(V + E) for the adjacency list and visited array (O(V) for Union-Find).

## Edge Cases

- No edges: answer `n`.
- Complete graph: answer `1`.
- Duplicate edges / self-loops: harmless for both approaches.

## Tips & Tricks

- "How many groups / provinces / friend circles / networks" is component counting.
- DFS for static graphs; Union-Find when edges are added over time or you only have an edge list.
- Union-Find count trick: `components = n`, decrement on every successful union.
- Common bug: only running one DFS from vertex 0, which misses other components.

## Interview Follow-ups

- Number of Operations to Make Network Connected (LC 1319): answer is `components - 1` if `E >= n-1`.
- Size of the largest component.
- Accounts Merge (Union-Find over emails).
- Count components in a directed graph: weakly vs strongly connected (see Kosaraju).
