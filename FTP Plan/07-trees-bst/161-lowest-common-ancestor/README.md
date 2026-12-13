---
title: "Lowest common ancestor (LCA)"
number: 161
slug: 161-lowest-common-ancestor
level: Intermediate
related: dsa/11-trees/problems/06-lowest-common-ancestor
difficulty: Medium
patterns: [dfs, bottom-up]
link: https://leetcode.com/problems/lowest-common-ancestor-of-a-binary-tree/
---

> 📖 Full deep-dive with more approaches: [Lowest Common Ancestor of a Binary Tree](../../../dsa/11-trees/problems/06-lowest-common-ancestor/)

## Problem

Given a binary tree (**not** necessarily a BST) and two nodes `p` and `q` that both exist in it, return their **lowest common ancestor**: the deepest node that has both `p` and `q` as descendants. A node counts as a descendant of itself.

- **Input:** `root`, `p`, `q`.
- **Output:** the LCA node.

## Example

```text
Input:  root = [3,5,1,6,2,0,8,null,null,7,4]

                3
             /     \
            5       1
           / \     / \
          6   2   0   8
             / \
            7   4

p = 5, q = 1  ->  3   (they split at 3)
p = 5, q = 4  ->  5   (4 is below 5)
```

## Approach

Ask each subtree: "did you find `p` or `q`?" Each call returns `p`, `q`, the LCA, or null.

- If the current node **is** `p` or `q`, return it without searching deeper. If the other target is below it, this node is the LCA. If not, the other target is somewhere else, and a higher node will see results from both sides.
- If the left **and** right calls both return non-null, `p` and `q` are on different sides, so this node is the split point, which is the LCA.
- Otherwise pass up whichever side is non-null.

1. If `root` is null, `p`, or `q`, return `root`.
2. `L = lca(root->left)`, `R = lca(root->right)`.
3. If both are non-null, return `root`. Otherwise return `L ? L : R`.

## Dry Run

p = 7, q = 8:

| Node | L | R | returns |
|---|---|---|---|
| 6 | null | null | null |
| 7 | - | - | 7 (is p) |
| 4 | null | null | null |
| 2 | 7 | null | 7 |
| 5 | null (from 6) | 7 | 7 |
| 1 | null (from 0) | 8 | 8 |
| 3 | 7 | 8 | **3** |

## Complexity

- **Time:** O(n). Each node is visited at most once.
- **Space:** O(h) recursion stack.

## Edge Cases

- `p` is an ancestor of `q`: return `p`, caught by the early return.
- `p == q`: return that node.
- If `p` or `q` might be **missing**, the early return gives a wrong answer. Count the matches with a full traversal instead (LC 1644).
- Two nodes with equal values: compare pointers, not values.

## Tips & Tricks

- Memory hook: **"found on both sides means I'm the answer"**.
- For a **BST**, use values instead: go left if both are smaller, right if both are larger, otherwise stop. That is O(h).
- With parent pointers it becomes "intersection of two linked lists" (LC 1650).
- Common mistake: returning `L || R` as a bool. You need the node pointer.

## Interview Follow-ups

- LCA in a BST (LC 235).
- LCA when nodes may be absent (LC 1644), or of many nodes (LC 1676).
- Many LCA queries on a static tree: binary lifting gives O(log n) per query.
- Distance between two nodes = `depth(p) + depth(q) - 2 * depth(lca)`.
