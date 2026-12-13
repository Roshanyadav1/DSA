---
title: "Count nodes of tree"
number: 156
slug: 156-count-nodes-of-tree
level: Basic
difficulty: Easy
patterns: [dfs, binary-search]
link: https://leetcode.com/problems/count-complete-tree-nodes/
---

## Problem

Given the `root` of a binary tree, return the total number of nodes.

- **Input:** the root of a binary tree. In the LeetCode version the tree is **complete**: every level is full except possibly the last, which is filled from the left.
- **Output:** an integer, the node count.

## Example

```text
Input:  root = [1,2,3,4,5,6]

            1
          /   \
         2     3
        / \   /
       4   5 6

Output: 6
```

## Approach

**Any tree (O(n)):** `count(node) = 1 + count(left) + count(right)` and `count(null) = 0`. This simple recursion works on every binary tree.

**Complete tree (O(log² n)):** if the leftmost depth equals the rightmost depth, the subtree is a **perfect** tree, so it has exactly `2^h - 1` nodes and you don't need to walk it. Otherwise recurse into both children. In a complete tree at least one of the two children is perfect, so only one path is explored deeply.

1. Measure `lh` by walking `left` pointers from the node, and `rh` by walking `right` pointers.
2. If `lh == rh`, return `(1 << lh) - 1`.
3. Otherwise return `1 + count(left) + count(right)`.

## Dry Run

The complete-tree version on the example:

| Node | lh | rh | perfect? | returns |
|---|---|---|---|---|
| 1 | 3 | 2 | no | 1 + c(2) + c(3) |
| 2 | 2 | 2 | yes | 3 |
| 3 | 2 | 1 | no | 1 + c(6) + c(null) |
| 6 | 1 | 1 | yes | 1 |
| 3 | - | - | - | 1 + 1 + 0 = 2 |
| 1 | - | - | - | 1 + 3 + 2 = **6** |

## Complexity

- **Simple DFS:** O(n) time and O(h) space.
- **Complete tree:** O(log² n) time. There are O(log n) recursion levels and each measures a height in O(log n). Space is O(log n).

## Edge Cases

- Empty tree gives 0.
- A perfect tree returns immediately at the root.
- A last level with a single node is the worst case for the shortcut, and it is still O(log² n).
- Use `1 << lh` only while `lh < 31`. That always holds for a realistic n.

## Tips & Tricks

- If the problem says **complete**, the interviewer expects better than O(n). Think "perfect subtree means a formula".
- Memory hook: "same left and right depth means `2^h - 1`, otherwise split".
- Common mistake: comparing `height(left)` with `height(right)` using the full height recursion. Measure only the spines.
- The plain recursion is the "sum over the tree" template. Sum of nodes and count of leaves have the same shape.

## Interview Follow-ups

- Count only the leaf nodes, or only the internal nodes.
- Binary-search the last level: index the leaves 0 to 2^h - 1 and check existence by following the index bits (also O(log² n)).
- Count the nodes in a given value range (#174 range sum is similar).
