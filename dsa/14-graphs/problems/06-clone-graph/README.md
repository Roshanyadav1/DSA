---
title: Clone Graph
slug: clone-graph
difficulty: Medium
order: 6
patterns: [graph, bfs, dfs, hashing]
companies: [Meta, Google, Amazon, Microsoft, Uber]
leetcode: https://leetcode.com/problems/clone-graph/
---

## Problem

Given a reference to a node in a **connected undirected** graph, return a **deep copy** of the graph.
Each node has an integer `val` and a list of `neighbors`:

```cpp
class Node { public: int val; vector<Node*> neighbors; };
```

The copy must consist of brand-new nodes with the same values and the same connections — no
pointer in the copy may point into the original graph. Node values are `1..n`, and the given node
is node 1.

## Examples

```text
Input:  adjList = [[2,4],[1,3],[2,4],[1,3]]

        1 ----- 2
        |       |
        4 ----- 3

Output: [[2,4],[1,3],[2,4],[1,3]]
Explanation: node 1's neighbours are 2 and 4, node 2's are 1 and 3, etc. The output has the same
shape but every node is a new object.
```

```text
Input:  adjList = [[]]
Output: [[]]
Explanation: one node with no neighbours.
```

```text
Input:  adjList = []
Output: []
Explanation: empty graph (null input).
```

## Constraints

- Number of nodes in `[0, 100]`
- `1 <= Node.val <= 100`, values are unique
- No repeated edges, no self-loops; the graph is connected.

## Intuition

Copying a **tree** is easy: copy the node, then recursively copy the children. A graph has
**cycles** (1 → 2 → 3 → 4 → 1), so naive recursion would loop forever and also create duplicate
copies of the same node.

Fix: keep a hashmap **original → copy**. It plays two roles:

1. **Visited set** — if a node is already in the map, we've copied (or are copying) it; don't recurse.
2. **Lookup** — when wiring neighbours, we need the *copy* of each neighbour; the map hands it over.

```text
map after visiting 1, 2:   {1 -> 1', 2 -> 2'}
processing edge 2 - 1:     1 already in map -> 2'.neighbors.push_back(map[1]) = 1'
```

## Approach 1: Brute Force

Two passes without a map-as-you-go: (1) traverse the graph and collect all nodes into a list;
create a copy for each and store them in an array indexed by `val`. (2) For each original node,
push `copies[neighbor->val]` into its copy's neighbours.

- **Time O(V + E)**, **Space O(V)** — actually optimal asymptotically, but relies on values being
  unique small integers; the hashmap approach works for any graph and does it in one pass.

## Approach 2: Optimal

BFS with a hashmap:

1. If `node` is null return null.
2. `copies[node] = new Node(node->val)`; push `node` into a queue.
3. While the queue is non-empty:
   1. Pop `u`.
   2. For each neighbour `v` of `u`:
      1. If `v` is not in `copies`: create `copies[v] = new Node(v->val)` and push `v`.
      2. `copies[u]->neighbors.push_back(copies[v])`.
4. Return `copies[node]`.

(DFS version: `clone(u)`: if in map return it; create copy, store it **before** recursing, then
`copy->neighbors.push_back(clone(v))` for each neighbour.)

## Dry Run

Example 1 (square 1-2-3-4):

| pop u | neighbour v | v new? | action | queue after |
|---|---|---|---|---|
| — | — | — | copy 1' | [1] |
| 1 | 2 | yes | copy 2', 1'→2' | [2] |
| 1 | 4 | yes | copy 4', 1'→4' | [2, 4] |
| 2 | 1 | no | 2'→1' | [4] |
| 2 | 3 | yes | copy 3', 2'→3' | [4, 3] |
| 4 | 1 | no | 4'→1' | [3] |
| 4 | 3 | no | 4'→3' | [3] |
| 3 | 2 | no | 3'→2' | [] |
| 3 | 4 | no | 3'→4' | [] |

Result: 1'[2',4'], 2'[1',3'], 3'[2',4'], 4'[1',3'] ✔ — 4 new nodes, 8 directed neighbour links.

## Complexity

- **Time: O(V + E)** — every node is copied once and every adjacency entry is processed once.
- **Space: O(V)** — the hashmap and queue (excluding the output graph itself).

## Edge Cases

- `node == nullptr` → return `nullptr`.
- Single node without neighbours → one new node with an empty list.
- Cycles → handled by the map (never copy a node twice).
- Make sure the copy never references originals — a quick test is checking `copy != original`
  for every node.

## Follow-ups & Interview Tips

- Store the copy in the map **before** exploring neighbours (DFS) — otherwise a cycle back to the
  node creates a second copy.
- Same pattern: **Copy List with Random Pointer** (LC 138) — map old → new, or interleave nodes.
- **Clone a binary tree with random pointers** (GFG) — again a map.
- Directed graphs / disconnected graphs: iterate over all nodes and clone each unvisited component.
- Mention that the map is both the visited set and the translation table — interviewers like hearing it.

## Related Problems

- [Copy List with Random Pointer](https://leetcode.com/problems/copy-list-with-random-pointer/)
- [Clone Binary Tree With Random Pointer](https://leetcode.com/problems/clone-binary-tree-with-random-pointer/)
- [Clone N-ary Tree](https://leetcode.com/problems/clone-n-ary-tree/)
- [GFG – Clone an Undirected Graph](https://www.geeksforgeeks.org/problems/clone-graph/1)
