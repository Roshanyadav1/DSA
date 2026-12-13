---
title: "Height of binary tree"
number: 155
slug: 155-height-of-binary-tree
level: Basic
related: dsa/11-trees/problems/02-maximum-depth
difficulty: Easy
patterns: [dfs, recursion]
link: https://www.geeksforgeeks.org/problems/height-of-binary-tree/1
---

> 📖 Full deep-dive with more approaches: [Maximum Depth of Binary Tree](../../../dsa/11-trees/problems/02-maximum-depth/)

## Problem

Given the `root` of a binary tree, return its **height**: the number of **nodes** on the longest path from the root down to a leaf. An empty tree has height 0.

- **Input:** the root of a binary tree.
- **Output:** an integer, the height.

> Some sources (GFG, textbooks) count **edges** instead. Then a single node has height 0 and an empty tree has height -1. The answer is always `nodes - 1`, so confirm the convention first.

## Example

```text
Input:  root = [1,2,3,4,5]

            1
           / \
          2   3
         / \
        4   5

Output: 3   (path 1 -> 2 -> 4 has 3 nodes; 2 edges)
```

## Approach

The height of a tree is one more than the taller of its two subtrees. You cannot know the node's answer until both children report back, so this is a **postorder** (bottom-up) recursion.

1. Base case: `height(nullptr) = 0`.
2. Recursively compute `lh = height(left)` and `rh = height(right)`.
3. Return `1 + max(lh, rh)`.

## Dry Run

| Node | lh | rh | returns |
|---|---|---|---|
| 4 | 0 | 0 | 1 |
| 5 | 0 | 0 | 1 |
| 2 | 1 | 1 | 2 |
| 3 | 0 | 0 | 1 |
| 1 | 2 | 1 | **3** |

## Complexity

- **Time:** O(n). Each node is visited once.
- **Space:** O(h) for the recursion stack. That is O(n) for a skewed tree.

## Edge Cases

- Empty tree gives 0 (or -1 if you count edges).
- A single node gives 1 (or 0 if you count edges).
- A skewed tree of n nodes gives n. Very deep trees may overflow the call stack, so use BFS (#160) there.

## Tips & Tricks

- This is the template for **every bottom-up tree problem**: "ask both children, combine, return".
- Diameter (#159) and balanced check (#162) are this same function plus one extra line.
- Common mistake: mixing the node and edge conventions. Decide what the base case returns before you code.
- Recognize it: "height", "depth", "levels", "longest root-to-leaf path".

## Interview Follow-ups

- Minimum depth (LC 111): be careful, a node with one child is **not** a leaf.
- Iterative height with a BFS level counter (#160).
- Height of every node in one pass (store the values in a map or in the node).
