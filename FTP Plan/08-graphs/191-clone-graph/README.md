---
title: "Clone graph"
number: 191
slug: 191-clone-graph
level: Intermediate
related: dsa/14-graphs/problems/06-clone-graph
difficulty: Medium
patterns: [bfs, dfs, hashing]
link: https://leetcode.com/problems/clone-graph/
---

> 📖 Full deep-dive with more approaches: [Clone Graph](../../../dsa/14-graphs/problems/06-clone-graph/)

## Problem

Given a pointer to a node of a connected undirected graph (each `Node` has `val` and
`vector<Node*> neighbors`), return a **deep copy**: brand-new nodes with the same values and the same
connections. No pointer in the copy may point into the original.

- **Input:** `Node* node` (node with `val = 1`, or `nullptr`)
- **Output:** `Node*` to the copy of the given node

## Example

```text
Input:  adjList = [[2,4],[1,3],[2,4],[1,3]]

        1 ----- 2
        |       |
        4 ----- 3

Output: [[2,4],[1,3],[2,4],[1,3]]   (same shape, all new objects)
```

## Approach

The graph has cycles, so a naive recursive copy would loop forever and also create duplicate copies
of the same node. A hash map `original -> clone` fixes both: it is the visited set **and** the way to
find an existing clone when wiring up edges.

1. If `node` is null, return null. Create `copies[node]` and push `node` into a queue.
2. Pop `u`. For each neighbour `v`:
   - if `v` has no clone yet, create `copies[v]` and push `v`;
   - append `copies[v]` to `copies[u]->neighbors`.
3. Return `copies[node]`.

## Dry Run

| Pop | Neighbour | New clone? | clone(u).neighbors |
|---|---|---|---|
| 1 | 2 | yes | [2'] |
| 1 | 4 | yes | [2',4'] |
| 2 | 1 | no | [1'] |
| 2 | 3 | yes | [1',3'] |
| 4 | 1, 3 | no | [1',3'] |
| 3 | 2, 4 | no | [2',4'] |

## Complexity

- **Time:** O(V + E), each node is cloned once and each adjacency entry is copied once.
- **Space:** O(V), the map and the queue.

## Edge Cases

- `nullptr` input: return `nullptr`.
- Single node with no neighbours.
- Self-loop: the map returns the clone of the node itself.

## Tips & Tricks

- "Deep copy a structure with cycles / shared references" means a map from old to new.
- In DFS, register the clone in the map **before** recursing into neighbours.
- Same trick: Copy List with Random Pointer.
- Verify in tests that no clone pointer equals an original pointer.

## Interview Follow-ups

- Copy List with Random Pointer (LC 138), Clone Binary Tree With Random Pointer.
- Clone a disconnected graph given all its nodes.
- Do it without a hash map (interleave copies, only possible for lists).
