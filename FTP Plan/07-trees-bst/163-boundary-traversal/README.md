---
title: "Boundary traversal"
number: 163
slug: 163-boundary-traversal
level: Intermediate
difficulty: Medium
patterns: [dfs, tree-traversal]
link: https://www.geeksforgeeks.org/problems/boundary-traversal-of-binary-tree/1
---

## Problem

Return the **boundary** of a binary tree, going **anti-clockwise** from the root, with no node repeated:

1. the root,
2. the **left boundary** top-down (the path that keeps going left, or right when there is no left child), excluding leaves,
3. **all leaves** from left to right,
4. the **right boundary** bottom-up, excluding leaves.

- **Input:** the root of a binary tree.
- **Output:** the list of boundary values.

## Example

```text
Input:  root = [1,2,3,4,5,6,7,null,null,8,9]

            1
          /   \
         2     3
        / \   / \
       4   5 6   7
          / \
         8   9

Root: 1 | Left boundary: 2 | Leaves: 4 8 9 6 7 | Right boundary (reversed): 3
Output: [1,2,4,8,9,6,7,3]
```

## Approach

Split the boundary into three parts that **never overlap**. The overlap is avoided by skipping leaves in both side walks, because the leaf pass adds every leaf exactly once.

1. If `root` is null, return `[]`. Add `root` unless it is a leaf. A single-node tree is handled by the leaf pass.
2. **Left boundary:** start at `root->left`. While the node exists, add it if it is not a leaf, then move `left` if possible, otherwise `right`.
3. **Leaves:** run a DFS (preorder) over the whole tree and add every leaf. Left-to-right order comes naturally.
4. **Right boundary:** start at `root->right`. Collect the non-leaf nodes while moving `right` if possible, otherwise `left`. Append them **reversed**.

## Dry Run

| Phase | Walk | Added | Result so far |
|---|---|---|---|
| root | 1 | 1 | [1] |
| left | 2 (not a leaf), 4 (leaf, stop) | 2 | [1,2] |
| leaves | DFS | 4, 8, 9, 6, 7 | [1,2,4,8,9,6,7] |
| right | 3 (not a leaf), 7 (leaf, stop) | reverse([3]) | [1,2,4,8,9,6,7,3] |

## Complexity

- **Time:** O(n). The leaf DFS touches every node, and the side walks are O(h).
- **Space:** O(h) for the recursion and the right-boundary buffer.

## Edge Cases

- A single node: output `[root]` once. Don't add it both as the root and as a leaf.
- No left subtree: the left boundary is empty. The root is still the start. (The LC 545 definition does **not** treat the right spine as the left boundary.)
- A skewed tree: one side walk plus a single leaf.
- A side walk that must turn: `2` has only a right child, so the walk continues right.

## Tips & Tricks

- Remember it as **"root, left wall down, floor left to right, right wall up"**.
- The two bugs everyone hits: counting a leaf twice (exclude leaves from the walls) and forgetting to reverse the right wall.
- Write a small `isLeaf(node)` helper. It makes all three phases read cleanly.
- The clockwise variant mirrors everything: root, right wall down, leaves right to left, left wall up.

## Interview Follow-ups

- Clockwise boundary traversal.
- LC 545 (premium) uses the same definition, so the same code works.
- Print only the leaves, or only the left view (the first node of each level, see #151).
