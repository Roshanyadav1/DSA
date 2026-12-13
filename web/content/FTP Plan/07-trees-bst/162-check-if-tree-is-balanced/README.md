---
title: "Check if tree is balanced"
number: 162
slug: 162-check-if-tree-is-balanced
level: Intermediate
difficulty: Easy
patterns: [dfs, bottom-up]
link: https://leetcode.com/problems/balanced-binary-tree/
---

## Problem

A binary tree is **height-balanced** if, at **every** node, the heights of the left and right subtrees differ by at most 1. Given `root`, return whether the tree is balanced.

- **Input:** the root of a binary tree.
- **Output:** `true` or `false`.

## Example

```text
Example 1:  [3,9,20,null,null,15,7]  -> true

            3
           / \
          9   20
             /  \
            15   7

Example 2:  [1,2,2,3,3,null,null,4,4]  -> false
            (at the root: left height 3, right height 1)

              1
             / \
            2   2
           / \
          3   3
         / \
        4   4
```

## Approach

- **Brute force O(n²):** at every node call `height(left)` and `height(right)`, compare them, and recurse. The heights get recomputed again and again.

**Optimal O(n):** compute the height bottom-up (#155) and use **-1 as a sentinel** meaning "already unbalanced". As soon as any subtree reports -1, or the heights differ by more than 1, return -1 all the way up. One pass checks everything.

1. `check(null) = 0`.
2. `lh = check(left)`. If it is -1, return -1. Do the same for `rh = check(right)`.
3. If `|lh - rh| > 1`, return -1.
4. Otherwise return `1 + max(lh, rh)`. The tree is balanced iff `check(root) != -1`.

## Dry Run

Example 2:

| Node | lh | rh | returns |
|---|---|---|---|
| 4 (both) | 0 | 0 | 1 |
| 3 (left) | 1 | 1 | 2 |
| 3 (right) | 0 | 0 | 1 |
| 2 (left) | 2 | 1 | 3 |
| 2 (right) | 0 | 0 | 1 |
| 1 | 3 | 1 | **-1** (difference 2) |

## Complexity

- **Time:** O(n). Each node is processed once, with an early exit on the first imbalance.
- **Space:** O(h) recursion stack.

## Edge Cases

- Empty tree: balanced.
- A single node: balanced.
- A tree where the root's subtrees have equal height but a deeper node is unbalanced. You must check **every** node, not only the root.
- A two-node chain is balanced. A three-node chain is not.

## Tips & Tricks

- Pattern: **"height with a sentinel"**. Combine the check and the computation in one return value.
- Recognize it: "balanced", "AVL property", "heights differ by at most 1".
- Common mistake: checking only the root's subtrees.
- `std::optional<int>` or a `pair<bool,int>` is a cleaner alternative to -1 if the interviewer prefers.

## Interview Follow-ups

- Balance a BST (LC 1382): inorder to a sorted array, then rebuild from the middle.
- Convert a sorted array to a balanced BST (LC 108).
- How do AVL trees keep this property after an insert? Rotations.
