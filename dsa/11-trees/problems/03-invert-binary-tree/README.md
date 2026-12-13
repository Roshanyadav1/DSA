---
title: Invert Binary Tree
slug: invert-binary-tree
difficulty: Easy
order: 3
patterns: [tree, dfs, bfs, recursion]
companies: [Google, Amazon, Meta, Microsoft]
leetcode: https://leetcode.com/problems/invert-binary-tree/
---

## Problem

Given the `root` of a binary tree, **invert** it — produce its mirror image, where every node's
left and right children are swapped — and return the root.

## Examples

```text
Input:  root = [4,2,7,1,3,6,9]

          4                    4
        /   \                /   \
       2     7     ==>      7     2
      / \   / \            / \   / \
     1   3 6   9          9   6 3   1

Output: [4,7,2,9,6,3,1]
```

```text
Input:  root = [2,1,3]
Output: [2,3,1]
```

```text
Input:  root = []
Output: []
```

## Constraints

- Number of nodes in `[0, 100]`
- `-100 <= Node.val <= 100`

## Intuition

A mirror image of a tree = the **mirror of the right subtree** becomes the new left, and the
**mirror of the left subtree** becomes the new right. That's recursive, and every node does the
same small job: **swap my two children**, then let the children do the same.

It does not matter whether you swap before (preorder) or after (postorder) recursing — every
node gets swapped exactly once either way. (Inorder is the trap: after swapping at the node, the
"right" you would recurse into is the subtree you already processed.)

## Approach 1: Brute Force

Build a **new** mirrored tree: `mirror(n) = new TreeNode(n->val, mirror(n->right), mirror(n->left))`.
Also O(n) time but uses O(n) extra memory for the copy. Fine if the original must stay unchanged.

## Approach 2: Optimal

In-place recursion:

1. If `root` is null, return null.
2. Swap `root->left` and `root->right`.
3. Recursively invert `root->left` and `root->right`.
4. Return `root`.

Iterative alternative: BFS with a queue — pop a node, swap its children, push the non-null children.

## Dry Run

Example 1 (preorder swapping):

| visit | children before | children after swap | tree level 1/2 after this step |
|---|---|---|---|
| 4 | (2, 7) | (7, 2) | 4: [7, 2], 7: [6, 9], 2: [1, 3] |
| 7 | (6, 9) | (9, 6) | 7: [9, 6] |
| 9 | (null, null) | (null, null) | — |
| 6 | (null, null) | (null, null) | — |
| 2 | (1, 3) | (3, 1) | 2: [3, 1] |
| 3, 1 | leaves | — | final: [4,7,2,9,6,3,1] |

## Complexity

- **Time: O(n)** — each node is visited and swapped once.
- **Space: O(h)** — recursion depth (O(w) for the BFS version).

## Edge Cases

- Empty tree → return null.
- Single node → unchanged.
- Node with only one child → the child moves to the other side.
- Skewed tree → becomes skewed the other way.

## Follow-ups & Interview Tips

- Famous because of a tweet ("Google: 90% of our engineers use the software you wrote (Homebrew),
  but you can't invert a binary tree on a whiteboard") — expect it as a warm-up.
- **Symmetric Tree** (LC 101): a tree is symmetric if it equals its own inversion — but check it
  without modifying, using mirror recursion `isMirror(a->left, b->right)`.
- Ask whether in-place modification is allowed; if not, use the copy approach.

## Related Problems

- [Symmetric Tree](https://leetcode.com/problems/symmetric-tree/)
- [Same Tree](https://leetcode.com/problems/same-tree/)
- [Flip Equivalent Binary Trees](https://leetcode.com/problems/flip-equivalent-binary-trees/)
- [GFG – Mirror Tree](https://www.geeksforgeeks.org/problems/mirror-tree/1)
