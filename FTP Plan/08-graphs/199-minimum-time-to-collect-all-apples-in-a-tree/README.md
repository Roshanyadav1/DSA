---
title: "Minimum time to collect all apples in a tree"
number: 199
slug: 199-minimum-time-to-collect-all-apples-in-a-tree
level: Advanced
difficulty: Medium
patterns: [tree-dfs, postorder]
link: https://leetcode.com/problems/minimum-time-to-collect-all-apples-in-a-tree/
---

## Problem

An undirected tree has `n` vertices `0..n-1`, given as an edge list. `hasApple[i]` tells whether
vertex `i` has an apple. Walking one edge takes 1 second. Starting **and ending** at vertex 0, return
the minimum time to collect all apples.

- **Input:** `n`, `edges`, `vector<bool> hasApple`
- **Output:** minimum seconds

## Example

```text
Input:  n = 7, edges = [[0,1],[0,2],[1,4],[1,5],[2,3],[2,6]]
        hasApple = [F,F,T,F,T,T,F]

                0
              /   \
             1     2*
            / \   / \
           4*  5* 3  6        (* = apple)

Output: 8      edges 0-1, 1-4, 1-5, 0-2, each walked twice

Input:  same tree, hasApple = [F,F,T,F,F,T,F]
Output: 6      edges 0-1, 1-5, 0-2
```

## Approach

Since we must return to the root, every edge we use is walked exactly **twice** (down and back up).
An edge `parent - v` is needed **iff the subtree of `v` contains at least one apple**. So the answer is
`2 ×` (number of edges leading into apple-containing subtrees), computed bottom-up with a post-order DFS.

1. Build the adjacency list (the tree is undirected, so pass the parent to avoid going back).
2. `dfs(u, parent)` returns the time spent inside `u`'s subtree:
   - for each child `v`: `t = dfs(v, u)`; if `t > 0` or `hasApple[v]`, add `t + 2`.
3. Answer: `dfs(0, -1)`.

## Dry Run

| Node | Children results | Returns |
|---|---|---|
| 4 | leaf | 0 (but has apple, so parent adds 0+2) |
| 5 | leaf | 0 (apple, parent adds 2) |
| 1 | 4 → 2, 5 → 2 | 4 |
| 3, 6 | leaves, no apples | 0, contribute nothing |
| 2 | 3 → 0, 6 → 0 | 0 (but 2 has an apple, root adds 2) |
| 0 | 1 → 4+2 = 6, 2 → 0+2 = 2 | **8** |

## Complexity

- **Time:** O(n), each vertex and edge is visited once.
- **Space:** O(n), adjacency list and recursion depth (up to n for a path-shaped tree).

## Edge Cases

- No apples: 0.
- Apple only at the root: 0 (no walking needed).
- Edges may be given in any direction (`[child, parent]`), so build an undirected graph.
- Deep path tree (n = 1e5): recursion may be deep; an iterative post-order avoids overflow.

## Tips & Tricks

- "Visit some nodes of a tree and return" means each needed edge costs 2.
- Ask "does this subtree contain a target?", a classic post-order (bottom-up) question.
- Don't assume `edges[i][0]` is the parent; pass the parent in DFS instead.
- No return needed? Then answer = `2·(needed edges) − (depth of the deepest needed node)`.

## Interview Follow-ups

- Collect Coins in a Tree (LC 2603): collect within distance 2, trim leaves.
- Minimum time **without** returning to the root.
- Sum of distances / number of nodes with a property in each subtree.
