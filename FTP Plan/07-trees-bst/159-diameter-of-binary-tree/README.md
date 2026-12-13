---
title: "Diameter of binary tree"
number: 159
slug: 159-diameter-of-binary-tree
level: Basic
related: dsa/11-trees/problems/04-diameter-of-binary-tree
difficulty: Easy
patterns: [dfs, bottom-up, global-answer]
link: https://leetcode.com/problems/diameter-of-binary-tree/
---

> 📖 Full deep-dive with more approaches: [Diameter of Binary Tree](../../../dsa/11-trees/problems/04-diameter-of-binary-tree/)

## Problem

Return the **diameter** of a binary tree: the number of **edges** on the longest path between any two nodes. The path does **not** have to pass through the root.

- **Input:** the root of a binary tree.
- **Output:** an integer, the number of edges on the longest path.

## Example

```text
Input:  root = [1,2,3,4,5]

            1
           / \
          2   3
         / \
        4   5

Output: 3   (4 -> 2 -> 1 -> 3, or 5 -> 2 -> 1 -> 3)
```

## Approach

Every path has one **highest node** where it bends. If the path bends at node `x`, its length is `height(x->left) + height(x->right)` edges, counting height in nodes. So compute heights bottom-up as in #155, and at each node update a global best with `lh + rh`.

- **Brute force:** call `height()` separately at every node. That is O(n²) on a skewed tree.

1. Write `height(node)`, which returns 0 for null.
2. Inside it, after computing `lh` and `rh`, set `best = max(best, lh + rh)`.
3. Return `1 + max(lh, rh)` to the parent. Return `best` at the end.

## Dry Run

| Node | lh | rh | lh + rh | best | returns |
|---|---|---|---|---|---|
| 4 | 0 | 0 | 0 | 0 | 1 |
| 5 | 0 | 0 | 0 | 0 | 1 |
| 2 | 1 | 1 | 2 | 2 | 2 |
| 3 | 0 | 0 | 0 | 2 | 1 |
| 1 | 2 | 1 | 3 | **3** | 3 |

## Complexity

- **Time:** O(n). A single postorder pass.
- **Space:** O(h) recursion stack.

## Edge Cases

- Empty tree or a single node gives 0.
- A two-node tree gives 1.
- The longest path may sit entirely inside one subtree. The global `best` handles that.
- Some versions count **nodes** on the path. Then the answer is `best + 1`.

## Tips & Tricks

- Pattern: **"return one thing, record another"**. The recursion returns height to the parent but updates the answer with a value that bends through the node.
- The same skeleton solves max path sum (#168) and longest univalue path (LC 687).
- Common mistake: returning `lh + rh` to the parent. A parent can only extend **one** arm.
- Confirm edges vs nodes before coding.

## Interview Follow-ups

- Diameter of an N-ary tree: keep the top two child heights.
- Diameter of a general tree or graph: BFS from any node to the farthest node `u`, then BFS from `u`.
- Return the actual path, not only its length.
