---
title: "Build tree from inorder & preorder"
number: 170
slug: 170-build-tree-from-inorder-and-preorder
level: Intermediate
difficulty: Medium
patterns: [divide-and-conquer, hashing, recursion]
link: https://leetcode.com/problems/construct-binary-tree-from-preorder-and-inorder-traversal/
---

## Problem

Given the `preorder` and `inorder` traversals of a binary tree with **unique** values, rebuild the tree and return its root.

- **Input:** two integer arrays of the same length n.
- **Output:** the root of the reconstructed tree.

## Example

```text
Input:  preorder = [3,9,20,15,7]
        inorder  = [9,3,15,20,7]

            3
           / \
          9   20
             /  \
            15   7

Output: [3,9,20,null,null,15,7]
```

## Approach

- **Preorder** tells you **who the root is**: always the next unused element.
- **Inorder** tells you **who is on which side**: everything left of the root in inorder is the left subtree, and everything right of it is the right subtree.

Take the root from preorder, find it in inorder to split, and recurse. Build the **left subtree first**, because preorder lists the whole left subtree before the right one. A shared `preIdx` then automatically points at the next subtree's root.

- **Brute force:** a linear search for the root in inorder at each step. That is O(n²) on a skewed tree.

1. Store `pos[value] = index in inorder` in a hash map.
2. `build(lo, hi)` builds the tree for `inorder[lo..hi]`. If `lo > hi`, return null.
3. `rootVal = preorder[preIdx++]` and `m = pos[rootVal]`.
4. `root->left = build(lo, m - 1)`, then `root->right = build(m + 1, hi)`.

## Dry Run

| preIdx | root | inorder range | m | left range | right range |
|---|---|---|---|---|---|
| 0 | 3 | [0,4] | 1 | [0,0] | [2,4] |
| 1 | 9 | [0,0] | 0 | empty | empty |
| 2 | 20 | [2,4] | 3 | [2,2] | [4,4] |
| 3 | 15 | [2,2] | 2 | empty | empty |
| 4 | 7 | [4,4] | 4 | empty | empty |

## Complexity

- **Time:** O(n). Each node is created once with an O(1) map lookup.
- **Space:** O(n) for the map, plus O(h) recursion.

## Edge Cases

- Empty arrays give null.
- A single element gives one node.
- A skewed tree (preorder equals inorder means a right chain): recursion depth n.
- **Duplicate values break this method**, because the split point becomes ambiguous. Confirm the values are unique.

## Tips & Tricks

- Mantra: **"preorder picks, inorder splits"**.
- Always recurse **left before right** when consuming preorder.
- Postorder plus inorder (LC 106) works the same way, but reads postorder **from the end** and builds **right before left**.
- Preorder plus postorder does **not** determine a unique tree in general. LC 889 asks for any valid one, assuming a full binary tree.
- Common mistake: slicing new vectors at each call. That costs O(n²) time and memory, so pass index ranges instead.

## Interview Follow-ups

- Build from inorder and postorder (LC 106).
- Build from preorder and postorder (LC 889).
- Build a BST from preorder alone (LC 1008), using value bounds in O(n).
- Build from level order and inorder (GFG).
