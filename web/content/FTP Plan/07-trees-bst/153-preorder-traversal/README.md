---
title: "Preorder traversal"
number: 153
slug: 153-preorder-traversal
level: Basic
visualizer: tree-traversal
related: dsa/11-trees/problems/01-binary-tree-traversals
difficulty: Easy
patterns: [dfs, stack, recursion]
link: https://leetcode.com/problems/binary-tree-preorder-traversal/
---

> 📖 Full deep-dive with more approaches: [Binary Tree Traversals (Preorder, Inorder, Postorder)](../../../dsa/11-trees/problems/01-binary-tree-traversals/)

## Problem

Given the `root` of a binary tree, return the values in **preorder**: the node first, then its left subtree, then its right subtree.

- **Input:** the root of a binary tree.
- **Output:** a list of values in Node, Left, Right order.

## Example

```text
Input:  root = [1,2,3,4,5,null,6]

             1
           /   \
          2     3
         / \     \
        4   5     6

Output: [1,2,4,5,3,6]
```

## Approach

Preorder visits a node the moment you reach it, so the iterative version is easy: pop a node, record it, and push its children. A stack is LIFO, so push the **right child first** and the left child is processed first.

1. If `root` is null, return `[]`. Otherwise push `root`.
2. While the stack is not empty, pop `n` and append `n->val`.
3. Push `n->right` if it exists, then `n->left` if it exists.

## Dry Run

| Step | Pop | Output | Stack after (bottom to top) |
|---|---|---|---|
| 1 | 1 | [1] | [3,2] |
| 2 | 2 | [1,2] | [3,5,4] |
| 3 | 4 | [1,2,4] | [3,5] |
| 4 | 5 | [1,2,4,5] | [3] |
| 5 | 3 | [1,2,4,5,3] | [6] |
| 6 | 6 | [1,2,4,5,3,6] | [] |

## Complexity

- **Time:** O(n). Each node is pushed and popped once.
- **Space:** O(h) for the recursive version. The iterative stack holds at most about h + 1 pending right children, so it is O(h) as well.

## Edge Cases

- Empty tree gives `[]`. Don't push `nullptr`.
- A single node gives `[val]`.
- Skewed trees work the same way. Only the stack depth changes.

## Tips & Tricks

- **Pre** = the node comes **pre**viously, before its children.
- Preorder is the natural order for **copying or serializing** a tree (#169): the parent must exist before its children.
- Common mistake: pushing left before right, which gives Node, Right, Left.
- Node, Right, Left reversed is postorder. That is the classic trick in #154.

## Interview Follow-ups

- Serialize a tree with preorder and null markers (#169).
- Build a tree from preorder and inorder (#170).
- Flatten a binary tree to a linked list in preorder (LC 114).
- N-ary tree preorder (LC 589).
