---
title: "Inorder traversal"
number: 152
slug: 152-inorder-traversal
level: Basic
visualizer: tree-traversal
related: dsa/11-trees/problems/01-binary-tree-traversals
difficulty: Easy
patterns: [dfs, stack, recursion]
link: https://leetcode.com/problems/binary-tree-inorder-traversal/
---

> 📖 Full deep-dive with more approaches: [Binary Tree Traversals (Preorder, Inorder, Postorder)](../../../dsa/11-trees/problems/01-binary-tree-traversals/)

## Problem

Given the `root` of a binary tree, return the values in **inorder**: the left subtree, then the node, then the right subtree.

- **Input:** the root of a binary tree.
- **Output:** a list of values in Left, Node, Right order.

## Example

```text
Input:  root = [1,2,3,4,5,null,6]

             1
           /   \
          2     3
         / \     \
        4   5     6

Output: [4,2,5,1,3,6]
```

## Approach

Inorder means "finish everything on my left before me". The recursive version is three lines. The iterative version simulates the call stack: slide down the left spine pushing nodes, pop one (it has no unvisited left part left), visit it, then move to its right child. On a BST this prints the values in **sorted order**.

1. Set `cur = root` and start with an empty stack.
2. While `cur` exists or the stack is not empty:
3. Push `cur` and move `cur = cur->left` until `cur` is null.
4. Pop the top node, record its value, and set `cur = node->right`.

## Dry Run

| Step | Action | Stack (bottom to top) | Output |
|---|---|---|---|
| 1 | push 1, 2, 4 | [1,2,4] | [] |
| 2 | pop 4, cur = null | [1,2] | [4] |
| 3 | pop 2, cur = 5 | [1] | [4,2] |
| 4 | push 5, pop 5 | [1] | [4,2,5] |
| 5 | pop 1, cur = 3 | [] | [4,2,5,1] |
| 6 | push 3, pop 3, cur = 6 | [] | [4,2,5,1,3] |
| 7 | push 6, pop 6 | [] | [4,2,5,1,3,6] |

## Complexity

- **Time:** O(n). Each node is pushed and popped exactly once.
- **Space:** O(h). The stack holds one root-to-leaf path. That is O(log n) when balanced and O(n) when skewed.

## Edge Cases

- Empty tree gives `[]`.
- A left-skewed tree pushes all n nodes before the first pop.
- A right-skewed tree keeps the stack at size 1.

## Tips & Tricks

- "Sorted order of a BST", "kth smallest", "validate BST" all mean inorder.
- Memory hook: the **in**-order visit happens **in** between the two subtrees.
- Common mistake: a loop condition of `while (!st.empty())` alone. You need `cur || !st.empty()`, because the stack is empty while you step into a right subtree.
- Need O(1) extra space? Use Morris traversal (#171).

## Interview Follow-ups

- Do it without recursion or a stack: Morris traversal (#171).
- Build a BST iterator with `next()` and `hasNext()` (LC 173), using the same stack idea.
- Kth smallest in a BST (#172): stop after k pops.
