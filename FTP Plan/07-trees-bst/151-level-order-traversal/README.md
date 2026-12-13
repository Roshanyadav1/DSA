---
title: "Level order traversal"
number: 151
slug: 151-level-order-traversal
level: Basic
visualizer: tree-level-order
related: dsa/11-trees/problems/05-level-order-traversal
difficulty: Medium
patterns: [bfs, queue]
link: https://leetcode.com/problems/binary-tree-level-order-traversal/
---

> 📖 Full deep-dive with more approaches: [Binary Tree Level Order Traversal](../../../dsa/11-trees/problems/05-level-order-traversal/)

## Problem

Given the `root` of a binary tree, return its node values level by level, left to right.

- **Input:** the root of a binary tree (possibly empty).
- **Output:** a list of levels, each level a list of values from left to right.

## Example

```text
Input:  root = [3,9,20,null,null,15,7]

            3          <- level 0
           / \
          9   20       <- level 1
             /  \
            15   7     <- level 2

Output: [[3],[9,20],[15,7]]
```

## Approach

A queue (FIFO) hands nodes back in the order they were discovered, which is exactly "top to bottom, left to right". The only trick is knowing where one level ends: at the start of each round, the queue holds **exactly one full level**, so freeze its size.

1. If `root` is null, return `[]`. Otherwise push `root`.
2. While the queue is not empty: let `sz = q.size()`.
3. Pop `sz` nodes, append each value to `level`, and push its non-null left then right child.
4. Append `level` to the answer.

## Dry Run

| Round | Queue at start | sz | level | Queue after |
|---|---|---|---|---|
| 1 | [3] | 1 | [3] | [9,20] |
| 2 | [9,20] | 2 | [9,20] | [15,7] |
| 3 | [15,7] | 2 | [15,7] | [] |

## Complexity

- **Time:** O(n). Every node is pushed and popped once.
- **Space:** O(w), where w is the maximum width. The queue holds at most one level plus its children, which is up to about n/2 nodes for a full tree.

## Edge Cases

- Empty tree: return `[]` and never push `nullptr`.
- A single node gives `[[root]]`.
- A skewed tree (a linked list) gives one value per level.

## Tips & Tricks

- "Level by level", "row by row", "nearest first" all point to BFS with a queue.
- Read `q.size()` **before** the inner loop. Reading it inside the loop condition mixes levels together.
- The same frozen-size loop gives right side view, level averages, zigzag, and max width.
- Push children only when they are non-null, so the queue never holds nulls.

## Interview Follow-ups

- Bottom-up order (LC 107): reverse the answer at the end.
- Right side view (LC 199): keep the last value of each level.
- Zigzag order (LC 103): see problem #165.
- Can you do it with DFS? Yes, pass `depth` and append to `ans[depth]`.
