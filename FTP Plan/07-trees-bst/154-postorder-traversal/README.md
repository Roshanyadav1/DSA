---
title: "Postorder traversal"
number: 154
slug: 154-postorder-traversal
level: Basic
visualizer: tree-traversal
related: dsa/11-trees/problems/01-binary-tree-traversals
difficulty: Easy
patterns: [dfs, stack, recursion]
link: https://leetcode.com/problems/binary-tree-postorder-traversal/
---

> 📖 Full deep-dive with more approaches: [Binary Tree Traversals (Preorder, Inorder, Postorder)](../../../dsa/11-trees/problems/01-binary-tree-traversals/)

## Problem

Given the `root` of a binary tree, return the values in **postorder**: the left subtree, then the right subtree, then the node.

- **Input:** the root of a binary tree.
- **Output:** a list of values in Left, Right, Node order.

## Example

```text
Input:  root = [1,2,3,4,5,null,6]

             1
           /   \
          2     3
         / \     \
        4   5     6

Output: [4,5,2,6,3,1]
```

## Approach

Postorder visits a node only after **both** children are done. That makes it the shape of every bottom-up tree computation (height, diameter, balanced check). The iterative version uses a neat trick: a preorder that pushes left before right produces **Node, Right, Left**. Reversed, that is **Left, Right, Node**, which is postorder.

1. If `root` is null, return `[]`. Otherwise push `root`.
2. Pop `n` and append `n->val`. Push `n->left`, then `n->right`.
3. When the stack is empty, reverse the result.

## Dry Run

| Pop | Output (Node, Right, Left) | Stack after (bottom to top) |
|---|---|---|
| 1 | [1] | [2,3] |
| 3 | [1,3] | [2,6] |
| 6 | [1,3,6] | [2] |
| 2 | [1,3,6,2] | [4,5] |
| 5 | [1,3,6,2,5] | [4] |
| 4 | [1,3,6,2,5,4] | [] |

Reversed: `[4,5,2,6,3,1]`.

## Complexity

- **Time:** O(n). One push and one pop per node, plus an O(n) reverse.
- **Space:** O(n) for the output. The stack itself is O(h) with the recursive version.

## Edge Cases

- Empty tree gives `[]`.
- A single node gives `[val]`.
- In a skewed tree the root is always last.

## Tips & Tricks

- **Post** = the node comes **post**, after its children. Use it when "the answer for a node needs the answers of its children" (height, size, deleting a tree).
- The reverse trick is the easiest iterative postorder to recall under pressure.
- Common mistake: forgetting to swap the push order compared with preorder.
- The true one-stack version (no reverse) tracks `lastVisited`. Know that it exists for when an interviewer forbids the reverse.

## Interview Follow-ups

- Do postorder with one stack and no reverse (track the previously visited node).
- Delete or free a whole tree (children must go before the parent).
- Height (#155), diameter (#159), and balanced check (#162) are all postorder in disguise.
