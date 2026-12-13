---
title: "Range sum of BST"
number: 174
slug: 174-range-sum-of-bst
level: Advanced
difficulty: Easy
patterns: [bst, dfs, pruning]
link: https://leetcode.com/problems/range-sum-of-bst/
---

## Problem

Given the `root` of a BST and two integers `low` and `high`, return the **sum of all node values `v` with `low <= v <= high`**.

- **Input:** a BST root, `low`, and `high`.
- **Output:** the sum (use `long long` in general).

## Example

```text
Input:  root = [10,5,15,3,7,null,18], low = 7, high = 15

            10
           /  \
          5    15
         / \     \
        3   7     18

In range: 7, 10, 15  ->  Output: 32
```

## Approach

- **Brute force:** visit every node and add it if it's in range. That is O(n) and ignores the BST property.

**Pruned DFS:** the BST ordering tells you which subtrees **cannot** contain answers.

- If `node->val < low`, the node **and its whole left subtree** are too small. Go right only.
- If `node->val > high`, the node and its whole right subtree are too large. Go left only.
- Otherwise the node counts, and both sides may hold more answers.

1. `sum(null) = 0`.
2. If `val < low`, return `sum(right)`. If `val > high`, return `sum(left)`.
3. Otherwise return `val + sum(left) + sum(right)`.

## Dry Run

| Node | Check | Action | Returns |
|---|---|---|---|
| 10 | in range | 10 + sum(5) + sum(15) | 10 + 7 + 15 = **32** |
| 5 | < 7 | go right only (skip 3) | sum(7) = 7 |
| 7 | in range | 7 + sum(null) + sum(null) | 7 |
| 15 | in range | 15 + sum(null) + sum(18) | 15 + 0 = 15 |
| 18 | > 15 | go left only | sum(null) = 0 |

Node 3 is **never visited**.

## Complexity

- **Time:** O(h + m) on a balanced BST, where m is the number of nodes in range. The worst case is O(n), when every node is in range or the tree is skewed.
- **Space:** O(h) recursion stack.

## Edge Cases

- `low == high`: at most one matching value (for unique keys).
- The range covers everything: same as visiting the whole tree.
- The range is outside all values: you walk one path and return 0.
- Large sums: accumulate in `long long`.

## Tips & Tricks

- In any BST problem, ask **"which subtree can I skip?"** That is where the speedup comes from.
- The three-way branch (`< low`, `> high`, in range) is the same skeleton as **trim a BST** (LC 669) and **count nodes in a range**.
- Common mistake: returning 0 when `val < low` instead of exploring the right subtree. Larger values live there.
- An iterative stack version is the same logic: push only the children that can contain answers.

## Interview Follow-ups

- Trim a BST to `[low, high]` (LC 669).
- Count the nodes in a range, or list them in sorted order (inorder with pruning).
- Many range queries: precompute the inorder prefix sums and binary-search the bounds, giving O(log n) per query.
- The plain binary tree version (no BST): you can't prune, so it's O(n).
