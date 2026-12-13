---
title: Lowest Common Ancestor of a Binary Tree
slug: lowest-common-ancestor
difficulty: Medium
order: 6
patterns: [tree, dfs, bottom-up, recursion]
companies: [Meta, Amazon, Microsoft, LinkedIn, Google]
leetcode: https://leetcode.com/problems/lowest-common-ancestor-of-a-binary-tree/
---

## Problem

Given a binary tree and two of its nodes `p` and `q`, return their **lowest common ancestor
(LCA)**: the deepest node that has both `p` and `q` as descendants. A node counts as a
descendant of **itself**, so if `p` is an ancestor of `q`, the answer is `p`.

## Examples

```text
Input:  root = [3,5,1,6,2,0,8,null,null,7,4], p = 5, q = 1

                3
             /     \
            5       1
           / \     / \
          6   2   0   8
             / \
            7   4

Output: 3
Explanation: 5 is in the left subtree of 3, 1 is in the right subtree -> they split at 3.
```

```text
Input:  same tree, p = 5, q = 4
Output: 5
Explanation: 4 is below 5, and a node is its own descendant -> LCA is 5.
```

```text
Input:  same tree, p = 7, q = 8
Output: 3
```

## Constraints

- Number of nodes in `[2, 10^5]`
- `-10^9 <= Node.val <= 10^9`, all values unique
- `p != q`, and both exist in the tree.

## Intuition

Walking up from `p` and from `q`, the first node where their paths meet is the LCA. Equivalently,
walking **down** from the root: the LCA is the **split point** — the first node where `p` and `q`
end up in **different** subtrees (or the node *is* one of them).

Let each recursive call answer: *"Does my subtree contain p or q? If so, return the relevant node."*

- If the current node is `p` or `q`, return it (no need to look deeper: if the other one is below,
  this node is the LCA anyway; if not, the ancestor will discover the split).
- Ask the left and right subtrees.
- If **both** return non-null → `p` is on one side and `q` on the other → **this node is the LCA**.
- If only one side returns non-null → pass that up (it's either a found node or an already found LCA).

## Approach 1: Brute Force

Find the root-to-`p` path and the root-to-`q` path (two DFS runs storing paths), then walk both
paths together; the last common node is the LCA.

- **Time O(n)**, **Space O(n)** for the stored paths (plus recursion). Correct but needs two passes
  and extra memory. A parent-pointer map + ancestor set works similarly.

## Approach 2: Optimal

Single recursive pass:

1. If `root` is null, or `root == p`, or `root == q`, return `root`.
2. `left = LCA(root->left, p, q)`.
3. `right = LCA(root->right, p, q)`.
4. If both `left` and `right` are non-null, return `root` (split point).
5. Otherwise return whichever is non-null (`left ? left : right`).

## Dry Run

Example 1: `p = 5`, `q = 1`

| call on | reason / left result | right result | returns |
|---|---|---|---|
| 3 | recurse | — | — |
| 5 | **equals p** → return immediately | — | 5 |
| 1 | **equals q** → return immediately | — | 1 |
| 3 | left = 5 | right = 1 | both non-null → **3** |

Example 2: `p = 5`, `q = 4` — the call on 5 returns 5 immediately (never even looks at 4);
the call on 1 returns null (neither 0 nor 8 match). At 3: left = 5, right = null → return **5**. ✔

## Complexity

- **Time: O(n)** — each node visited at most once.
- **Space: O(h)** — recursion depth; O(n) for a skewed tree (10^5 nodes → consider iterative
  parent-map BFS if stack size is a concern).

## Edge Cases

- One node is the ancestor of the other → returns that ancestor (Example 2).
- `p` or `q` is the root → root.
- Skewed tree → still works; deep recursion.
- If `p` or `q` might **not exist** (LC 1644), this shortcut is wrong: you must finish the
  traversal and count how many targets were actually found.

## Follow-ups & Interview Tips

- **LCA in a BST** (LC 235): use ordering — go left if both are smaller, right if both bigger,
  else current node. O(h) and O(1) space.
- **Nodes with parent pointers** (LC 1650): like "intersection of two linked lists".
- **Many LCA queries**: binary lifting (O(log n) per query after O(n log n) preprocessing).
- **Distance between two nodes** = `depth(p) + depth(q) - 2 * depth(LCA)`.
- Explain *why* returning early at `p` is safe — interviewers often probe this.

## Related Problems

- [Lowest Common Ancestor of a Binary Search Tree](https://leetcode.com/problems/lowest-common-ancestor-of-a-binary-search-tree/)
- [Lowest Common Ancestor of a Binary Tree II](https://leetcode.com/problems/lowest-common-ancestor-of-a-binary-tree-ii/)
- [Lowest Common Ancestor of a Binary Tree III](https://leetcode.com/problems/lowest-common-ancestor-of-a-binary-tree-iii/)
- [Lowest Common Ancestor of Deepest Leaves](https://leetcode.com/problems/lowest-common-ancestor-of-deepest-leaves/)
- [GFG – Lowest Common Ancestor in a Binary Tree](https://www.geeksforgeeks.org/problems/lowest-common-ancestor-in-a-binary-tree/1)
