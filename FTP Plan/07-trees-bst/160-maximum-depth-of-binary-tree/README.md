---
title: "Maximum depth of binary tree"
number: 160
slug: 160-maximum-depth-of-binary-tree
level: Basic
related: dsa/11-trees/problems/02-maximum-depth
difficulty: Easy
patterns: [dfs, bfs]
link: https://leetcode.com/problems/maximum-depth-of-binary-tree/
---

> 📖 Full deep-dive with more approaches: [Maximum Depth of Binary Tree](../../../dsa/11-trees/problems/02-maximum-depth/)

## Problem

Given the `root` of a binary tree, return its **maximum depth**: the number of nodes on the longest root-to-leaf path. This is the same quantity as #155. This page focuses on the **iterative BFS** solution, which cannot overflow the call stack.

- **Input:** the root of a binary tree.
- **Output:** an integer, the depth (0 for an empty tree).

## Example

```text
Input:  root = [3,9,20,null,null,15,7]

            3          depth 1
           / \
          9   20       depth 2
             /  \
            15   7     depth 3

Output: 3
```

## Approach

The depth of a tree is just **the number of levels**. A level-order BFS (#151) already processes one level per round, so count the rounds.

- **Recursive DFS:** `1 + max(depth(left), depth(right))` (see #155). It is short but uses O(h) call stack, which can overflow on a skewed tree with about 10^5 nodes.

1. If `root` is null, return 0. Otherwise push `root` and set `depth = 0`.
2. While the queue is not empty: `depth++`, then pop exactly `q.size()` nodes and push their children.
3. Return `depth`.

## Dry Run

| Round | Queue at start | depth after round |
|---|---|---|
| 1 | [3] | 1 |
| 2 | [9,20] | 2 |
| 3 | [15,7] | 3 |
| end | [] | **3** |

## Complexity

- **Time:** O(n). Each node is enqueued once.
- **Space:** O(w) for the queue, where w is the widest level. The DFS version uses O(h) instead.

## Edge Cases

- Empty tree gives 0.
- A single node gives 1.
- A skewed chain of 10^5 nodes: BFS is safe, while recursion may crash.

## Tips & Tricks

- Choose by tree shape: **wide and shallow** trees favor DFS memory, **deep and narrow** trees favor BFS memory.
- "Depth" usually counts nodes (LC 104). "Height" in textbooks often counts edges. Ask which one.
- An iterative DFS with a stack of `(node, depth)` pairs is another stack-safe option.
- Common mistake: incrementing `depth` once per node instead of once per level.

## Interview Follow-ups

- Minimum depth (LC 111): with BFS, return at the **first leaf** you meet, which is an early exit.
- Maximum depth of an N-ary tree (LC 559).
- Return the deepest leaves, or the sum of the deepest leaves (LC 1302).
