---
title: "Check if two trees are identical"
number: 157
slug: 157-check-if-two-trees-are-identical
level: Basic
difficulty: Easy
patterns: [dfs, recursion]
link: https://leetcode.com/problems/same-tree/
---

## Problem

Given the roots `p` and `q` of two binary trees, return `true` if they are **identical**: the same shape **and** the same value in every corresponding node.

- **Input:** two tree roots (either may be null).
- **Output:** `true` or `false`.

## Example

```text
Example 1:
      1         1
     / \       / \
    2   3     2   3        -> true

Example 2:
      1         1
     /           \
    2             2        -> false (same values, different shape)
```

## Approach

Walk both trees **in lockstep**. Two trees are identical exactly when their roots match and their left subtrees are identical and their right subtrees are identical. The base cases handle the shape check.

(Comparing one traversal of each tree is **not** enough, because different shapes can share an inorder sequence. You would need null markers, as in #169.)

1. If both are null, return `true`.
2. If exactly one is null, or `p->val != q->val`, return `false`.
3. Return `same(p->left, q->left) && same(p->right, q->right)`.

## Dry Run

Example 1:

| Call (p, q) | Check | Result |
|---|---|---|
| (1, 1) | values equal, recurse | ... |
| (2, 2) | values equal, children both null | true |
| (3, 3) | values equal, children both null | true |
| (1, 1) | true && true | **true** |

Example 2: `(1,1)` recurses into the left pair `(2, null)`. Exactly one is null, so it returns **false** immediately.

## Complexity

- **Time:** O(min(n, m)). The walk stops at the first mismatch, and in the worst case it visits every node of the smaller tree.
- **Space:** O(h) recursion stack.

## Edge Cases

- Both trees empty gives `true`.
- One tree empty gives `false`.
- Same values in a different structure gives `false`.
- Duplicate values are fine. Structure plus values decide.

## Tips & Tricks

- Recognize it: "same", "identical", "equal trees". Also a building block for **subtree of another tree** (LC 572) and **symmetric tree** (LC 101).
- Put the null checks **first**, before dereferencing `->val`.
- `&&` short-circuits, so a mismatch on the left skips the right subtree for free.
- Symmetric tree uses the same code with mirrored pairs: `(p->left, q->right)` and `(p->right, q->left)`.

## Interview Follow-ups

- Symmetric tree (LC 101): is a tree a mirror of itself?
- Subtree of another tree (LC 572): run `same` at every node, or serialize and search the string.
- Flip-equivalent trees (LC 951): also allow swapping the children at any node.
- Iterative version: a BFS queue of node pairs.
