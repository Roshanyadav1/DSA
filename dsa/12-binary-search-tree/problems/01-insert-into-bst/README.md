---
title: Insert into a Binary Search Tree
slug: insert-into-bst
difficulty: Medium
order: 1
patterns: [bst, tree, recursion]
companies: [Amazon, Microsoft, Google, Apple]
leetcode: https://leetcode.com/problems/insert-into-a-binary-search-tree/
visualizer: bst-insert
---

## Problem

You are given the `root` of a BST and a value `val` that is **not** already in the tree. Insert
`val` so the tree is still a valid BST, and return the root. Many valid answers may exist; any
one is accepted.

## Examples

```text
Input:  root = [4,2,7,1,3], val = 5

          4                     4
         / \                   / \
        2   7      ==>        2   7
       / \                   / \  /
      1   3                 1  3 5

Output: [4,2,7,1,3,5]
Explanation: 5 > 4 go right; 5 < 7 go left; empty -> place 5 there.
```

```text
Input:  root = [40,20,60,10,30,50,70], val = 25
Output: [40,20,60,10,30,50,70,null,null,25]
Explanation: 25 < 40 left, 25 > 20 right, 25 < 30 left -> becomes 30's left child.
```

```text
Input:  root = [], val = 5
Output: [5]
```

## Constraints

- Number of nodes in `[0, 10^4]`
- `-10^8 <= Node.val, val <= 10^8`
- All values are unique; `val` does not exist in the tree.

## Intuition

Pretend you are **searching** for `val`. Because it isn't in the tree, the search will eventually
fall off the tree at a `nullptr` — and that empty spot is *exactly* where `val` belongs: every
comparison along the way agreed with the BST rule.

So: **the new node is always a leaf**, attached at the end of the search path. No restructuring
needed.

```text
search 5:  4 --(5>4)--> 7 --(5<7)--> null   => 7->left = new node(5)
```

## Approach 1: Brute Force

Collect all values with an inorder traversal, add `val`, sort, and rebuild a balanced BST from
the sorted array.

- **Time O(n log n)** (or O(n) with a merge-style insert), **Space O(n)**. Works, but throws away
  the existing structure for no reason.

## Approach 2: Optimal

Recursive (clean, returns the subtree root):

1. If `root` is null, return `new TreeNode(val)` — this is the empty spot.
2. If `val < root->val`: `root->left = insert(root->left, val)`.
3. Else: `root->right = insert(root->right, val)`.
4. Return `root`.

Iterative (O(1) extra space): walk down keeping `parent`; when the next child pointer is null,
attach the new node to `parent->left` or `parent->right`.

## Dry Run

Example 1: insert 5 into `[4,2,7,1,3]` (iterative version)

| step | cur | compare | direction | next |
|---|---|---|---|---|
| 1 | 4 | 5 > 4 | right | 7 |
| 2 | 7 | 5 < 7 | left | null → attach 5 as 7.left |

Example 2: insert 25

| step | cur | compare | direction |
|---|---|---|---|
| 1 | 40 | 25 < 40 | left → 20 |
| 2 | 20 | 25 > 20 | right → 30 |
| 3 | 30 | 25 < 30 | left → null → attach |

## Complexity

- **Time: O(h)** — one root-to-leaf path. O(log n) balanced, O(n) skewed.
- **Space: O(h)** recursive, **O(1)** iterative.

## Edge Cases

- Empty tree → the new node becomes the root (return it!).
- Inserting a new minimum or maximum → goes to the far-left / far-right leaf.
- Skewed tree (e.g., sorted inserts) → O(n) per insert; that's why balanced trees exist.
- Values near ±10^8 — no arithmetic, no overflow.

## Follow-ups & Interview Tips

- Point out that **the recursive version must reassign** `root->left = insert(...)` — the common bug
  is calling `insert(root->left, val)` and losing the new node.
- **What if duplicates were allowed?** Decide a side (e.g., equal goes right) or keep counts.
- **Balancing**: mention AVL/Red-Black rotations if the interviewer asks about worst cases.
- Natural follow-up: **Delete Node in a BST** (LC 450) — harder because of the two-children case.

## Related Problems

- [Search in a Binary Search Tree](https://leetcode.com/problems/search-in-a-binary-search-tree/)
- [Delete Node in a BST](https://leetcode.com/problems/delete-node-in-a-bst/)
- [Convert Sorted Array to Binary Search Tree](https://leetcode.com/problems/convert-sorted-array-to-binary-search-tree/)
- [GFG – Insert a node in a BST](https://www.geeksforgeeks.org/problems/insert-a-node-in-a-bst/1)
