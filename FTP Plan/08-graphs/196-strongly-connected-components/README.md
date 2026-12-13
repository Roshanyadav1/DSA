---
title: "Strongly connected components (Kosaraju’s)"
number: 196
slug: 196-strongly-connected-components
level: Advanced
difficulty: Hard
patterns: [dfs, kosaraju, graph-transpose]
link: https://www.geeksforgeeks.org/problems/strongly-connected-components-kosarajus-algo/1
---

## Problem

Given a **directed** graph with `V` vertices, return the number of **strongly connected components**
(SCCs): maximal groups where every vertex can reach every other vertex of the group.

- **Input:** `V`, `adj` (directed)
- **Output:** number of SCCs (optionally, the components themselves)

## Example

```text
Input:  V = 5, edges: 1->0, 0->2, 2->1, 0->3, 3->4

        1 <---- 2
         \     ^
          v   /
            0 ----> 3 ----> 4

Output: 3      SCCs: {0, 1, 2}, {3}, {4}
```

## Approach

Collapse every SCC into one node and you get a DAG. If we start a DFS inside a "sink" SCC (one with
no edges leaving it), it can only visit that SCC. Kosaraju finds sink SCCs in order:

- In the first DFS, the vertex that **finishes last** lies in a **source** SCC of the DAG.
- **Reversing all edges** turns source SCCs into sink SCCs.
- So DFS on the transposed graph in decreasing finish time; each DFS tree is exactly one SCC.

1. DFS the original graph; push each vertex on a stack when it **finishes**.
2. Build the transpose `radj` (edge `v -> u` for every `u -> v`).
3. Pop vertices from the stack; for each unvisited one, DFS in `radj` and count one SCC.

Brute force: for each pair check mutual reachability, O(V·(V+E)).

## Dry Run

Pass 1 (DFS from 0, adj 0:[2,3]): visit 0 → 2 → 1 (1→0 seen), finish 1, finish 2, visit 3 → 4,
finish 4, finish 3, finish 0. Stack (top first): `0, 3, 4, 2, 1`.

| Pop | Visited? | DFS on transpose collects | SCC count |
|---|---|---|---|
| 0 | no | 0 → 1 → 2 (2 → 0 seen) | 1: {0,1,2} |
| 3 | no | 3 (3 → 0 seen) | 2: {3} |
| 4 | no | 4 (4 → 3 seen) | 3: {4} |
| 2, 1 | yes | - | 3 |

## Complexity

- **Time:** O(V + E), two DFS passes plus building the transpose.
- **Space:** O(V + E), the transposed graph, stack and visited arrays.

## Edge Cases

- DAG: every vertex is its own SCC (count = V).
- Single big cycle: one SCC.
- Self-loops don't change the answer.
- Deep graphs: recursion may overflow; use iterative DFS for 1e5+ vertices.

## Tips & Tricks

- "Groups where everyone reaches everyone" in a **directed** graph means SCC.
- Remember 3 steps: **finish order, transpose, DFS in reverse finish order**.
- Tarjan's algorithm finds SCCs in one pass using `low-link` values (same idea as bridges).
- The SCC condensation graph is a DAG, so you can topo sort / DP on it afterwards.

## Interview Follow-ups

- Return the components themselves (collect vertices in the second DFS).
- Minimum edges to add to make the graph strongly connected: `max(#sources, #sinks)` of the condensation.
- 2-SAT is solved with SCCs on the implication graph.
- Implement Tarjan's single-pass version.
