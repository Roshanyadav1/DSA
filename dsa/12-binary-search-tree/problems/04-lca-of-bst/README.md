---
title: Lowest Common Ancestor of a Binary Search Tree
slug: lca-of-bst
difficulty: Medium
order: 4
patterns: [bst, tree, binary-search]
companies: [Amazon, Meta, LinkedIn, Microsoft, Twitter]
leetcode: https://leetcode.com/problems/lowest-common-ancestor-of-a-binary-search-tree/
---

## Problem

Given a BST and two nodes `p` and `q` in it, return their **lowest common ancestor** — the
deepest node that has both `p` and `q` as descendants (a node is a descendant of itself).

## Examples

```text
Input:  root = [6,2,8,0,4,7,9,null,null,3,5], p = 2, q = 8

              6
            /   \
           2     8
          / \   / \
         0   4 7   9
            / \
           3   5

Output: 6
Explanation: 2 < 6 < 8, so 6 is where the paths to p and q split.
```

```text
Input:  same tree, p = 2, q = 4
Output: 2
Explanation: 4 is in 2's subtree, and 2 is its own descendant.
```

```text
Input:  same tree, p = 3, q = 5
Output: 4
```

## Constraints

- Number of nodes in `[2, 10^5]`
- `-10^9 <= Node.val <= 10^9`, all values unique
- `p != q`, both exist in the BST.

## Intuition

In a general binary tree we had to search both subtrees. In a **BST the values tell us where
`p` and `q` are**:

- If both `p` and `q` are **smaller** than the current node → both are in the left subtree → the
  LCA is down-left.
- If both are **larger** → go right.
- Otherwise they are on **different sides** (or one of them *is* the current node) → this node is
  the split point = **LCA**.

```text
p=3, q=5:   6: both < 6 -> left
            2: both > 2 -> right
            4: 3 < 4 < 5 -> split -> answer 4
```

It's just a binary search for the "split point", following a single root-to-node path.

## Approach 1: Brute Force

Ignore the BST property and use the general binary-tree LCA (recurse both subtrees, return the node
where both sides report a hit).

- **Time O(n)**, **Space O(h)**. Correct but wastes the ordering information.

## Approach 2: Optimal

Iterative, O(1) space:

1. `cur = root`.
2. While `cur`:
   1. If `p->val < cur->val` and `q->val < cur->val` → `cur = cur->left`.
   2. Else if `p->val > cur->val` and `q->val > cur->val` → `cur = cur->right`.
   3. Else → return `cur` (split point, or `cur` equals p or q).

## Dry Run

Example 3: `p = 3`, `q = 5`

| step | cur | p vs cur | q vs cur | action |
|---|---|---|---|---|
| 1 | 6 | 3 < 6 | 5 < 6 | both smaller → left |
| 2 | 2 | 3 > 2 | 5 > 2 | both larger → right |
| 3 | 4 | 3 < 4 | 5 > 4 | split → **return 4** |

Example 2 (`p = 2`, `q = 4`): at 6 both smaller → left; at 2, `p == cur` (neither strictly smaller
nor strictly larger for both) → **return 2**.

## Complexity

- **Time: O(h)** — one path from the root; O(log n) balanced, O(n) skewed.
- **Space: O(1)** iterative (O(h) if written recursively).

## Edge Cases

- One node is an ancestor of the other → return the ancestor (Example 2).
- `p` or `q` is the root → root.
- `p > q` — the logic is symmetric, no need to order them.
- Large values (±10^9) — only comparisons, no subtraction, so no overflow. (Avoid the
  "`(p - cur) * (q - cur) > 0`" trick — it overflows!)

## Follow-ups & Interview Tips

- Contrast with the **general binary tree** LCA (O(n)) to show you understand *why* the BST is faster.
- Mention the overflow trap of the product trick above — interviewers sometimes test it.
- **Distance between two nodes in a BST** = depth(p) + depth(q) − 2·depth(LCA), all in O(h).
- If `p`/`q` might be missing, verify with two searches (O(h) each).

## Related Problems

- [Lowest Common Ancestor of a Binary Tree](https://leetcode.com/problems/lowest-common-ancestor-of-a-binary-tree/)
- [Lowest Common Ancestor of Deepest Leaves](https://leetcode.com/problems/lowest-common-ancestor-of-deepest-leaves/)
- [Search in a Binary Search Tree](https://leetcode.com/problems/search-in-a-binary-search-tree/)
- [GFG – Lowest Common Ancestor in a BST](https://www.geeksforgeeks.org/problems/lowest-common-ancestor-in-a-bst/1)
