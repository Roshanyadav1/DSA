---
title: "Mirror of a binary tree"
number: 158
slug: 158-mirror-of-a-binary-tree
level: Basic
related: dsa/11-trees/problems/03-invert-binary-tree
difficulty: Easy
patterns: [dfs, recursion]
link: https://leetcode.com/problems/invert-binary-tree/
---

> 📖 Full deep-dive with more approaches: [Invert Binary Tree](../../../dsa/11-trees/problems/03-invert-binary-tree/)

## Problem

Convert a binary tree into its **mirror image** in place: at every node, swap the left and right children. Return the root.

- **Input:** the root of a binary tree.
- **Output:** the root of the mirrored tree.

## Example

```text
Input:  root = [4,2,7,1,3,6,9]

          4                    4
        /   \                /   \
       2     7     ==>      7     2
      / \   / \            / \   / \
     1   3 6   9          9   6 3   1

Output: [4,7,2,9,6,3,1]
```

## Approach

A mirror flips left and right **at every level**, not only at the root. Swapping the root's children moves the subtrees to the correct sides, but their insides are still unflipped. So recursively mirror each subtree as well. The order doesn't matter (pre- or postorder both work) as long as every node gets exactly one swap.

1. If `root` is null, return null.
2. `swap(root->left, root->right)`.
3. Mirror `root->left` and `root->right` recursively, then return `root`.

## Dry Run

| Visit | Before swap (L, R) | After swap (L, R) |
|---|---|---|
| 4 | (2, 7) | (7, 2) |
| 7 | (6, 9) | (9, 6) |
| 9, 6 | leaves | nothing to do |
| 2 | (1, 3) | (3, 1) |

Level order afterwards: `[4,7,2,9,6,3,1]`.

## Complexity

- **Time:** O(n). One swap per node.
- **Space:** O(h) recursion stack. A BFS queue version uses O(w).

## Edge Cases

- Empty tree gives null.
- A single node is unchanged.
- A skewed tree becomes skewed the other way.

## Tips & Tricks

- Recognize it: "mirror", "invert", "flip horizontally".
- Inorder with the swap in the middle is a trap: after swapping you would recurse into the **same** subtree twice. Use pre- or postorder.
- Inorder of the mirror equals the reverse of the original inorder. That is a quick self-check.
- To keep the original tree, build a new mirrored copy instead of swapping in place.

## Interview Follow-ups

- Check whether two trees are mirrors of each other, or whether one tree is symmetric (LC 101).
- An iterative BFS version that swaps children while dequeuing.
- Return a mirrored **copy** without modifying the input.
