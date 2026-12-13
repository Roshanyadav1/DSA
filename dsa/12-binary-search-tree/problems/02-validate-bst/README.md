---
title: Validate Binary Search Tree
slug: validate-bst
difficulty: Medium
order: 2
patterns: [bst, tree, dfs, inorder]
companies: [Amazon, Meta, Microsoft, Bloomberg, Google]
leetcode: https://leetcode.com/problems/validate-binary-search-tree/
---

## Problem

Given the `root` of a binary tree, determine whether it is a **valid BST**:

- The left subtree of a node contains only keys **strictly less** than the node's key.
- The right subtree contains only keys **strictly greater** than the node's key.
- Both subtrees are themselves BSTs.

## Examples

```text
Input:  root = [2,1,3]

        2
       / \
      1   3

Output: true
```

```text
Input:  root = [5,1,4,null,null,3,6]

        5
       / \
      1   4        <- 4 is in 5's right subtree but 4 < 5
         / \
        3   6

Output: false
```

```text
Input:  root = [5,4,6,null,null,3,7]

        5
       / \
      4   6
         / \
        3   7      <- every parent/child pair looks fine, but 3 < 5 in 5's right subtree

Output: false
```

## Constraints

- Number of nodes in `[1, 10^4]`
- `-2^31 <= Node.val <= 2^31 - 1`   ← values can be `INT_MIN` / `INT_MAX`!

## Intuition

Example 3 is the trap: checking only each node against its children says "valid", but 3 sits in
the **right** subtree of 5, so it must be > 5.

Think of each node as living inside an **allowed open interval** `(low, high)` inherited from its
ancestors:

```text
                 5  (-inf, +inf)
                / \
   (-inf, 5)   4   6   (5, +inf)
                  / \
          (5, 6) 3   7 (6, +inf)
                 ^
                 3 is not in (5, 6) -> invalid
```

Going **left** tightens the upper bound to the parent's value; going **right** tightens the lower
bound. This is the "pass info down" (top-down) tree pattern.

Equivalent view: a tree is a BST **iff its inorder traversal is strictly increasing**.

## Approach 1: Brute Force

For every node, compute the max of its left subtree and the min of its right subtree (by full
traversals) and check `maxLeft < node < minRight`.

- Each check is O(subtree size) → **O(n^2)** for skewed trees. Space O(h).
- Or: write the inorder sequence to an array and check it's strictly increasing — O(n) time but
  O(n) extra space.

## Approach 2: Optimal

Bounds recursion (use `long long` so `INT_MIN`/`INT_MAX` node values don't collide with sentinels):

1. `valid(node, low, high)`:
   1. If `node` is null → `true`.
   2. If `node->val <= low` or `node->val >= high` → `false`.
   3. Return `valid(node->left, low, node->val) && valid(node->right, node->val, high)`.
2. Answer = `valid(root, LLONG_MIN, LLONG_MAX)`.

Alternative O(h)-space method: iterative inorder keeping `prev`; if `cur->val <= prev->val`, return false.

## Dry Run

Example 3: `[5,4,6,null,null,3,7]`

| call | node | low | high | in range? | action |
|---|---|---|---|---|---|
| 1 | 5 | -∞ | +∞ | yes | go left with (-∞, 5) |
| 2 | 4 | -∞ | 5 | yes | children null → true |
| 3 | 6 | 5 | +∞ | yes | go left with (5, 6) |
| 4 | 3 | 5 | 6 | **no (3 ≤ 5)** | return **false** |

Result propagates up → **false**.

## Complexity

- **Time: O(n)** — each node checked once (early exit on the first violation).
- **Space: O(h)** — recursion depth.

## Edge Cases

- Single node → true.
- Node value equals `INT_MIN` or `INT_MAX` (e.g. `[2147483647]`) → `int` sentinels would wrongly
  fail; `long long` bounds (or nullable pointers for bounds) fix it.
- Duplicates (`[2,2,2]`) → false, since the rule is *strict*.
- Violation deep in the tree (Example 3) — caught because bounds accumulate.

## Follow-ups & Interview Tips

- Explicitly show the **counter-example** (Example 3) to prove you know why local checks fail.
- Mention both approaches (bounds vs inorder) and their trade-offs; the inorder approach reuses
  the "inorder of a BST is sorted" fact.
- Follow-up **Recover BST** (LC 99): inorder has one or two "drops"; swap those nodes.
- Follow-up **Largest BST subtree** (LC 333) / **Max Sum BST** (LC 1373): bottom-up returning
  `(isBST, min, max, size/sum)`.

## Related Problems

- [Recover Binary Search Tree](https://leetcode.com/problems/recover-binary-search-tree/)
- [Maximum Sum BST in Binary Tree](https://leetcode.com/problems/maximum-sum-bst-in-binary-tree/)
- [Kth Smallest Element in a BST](https://leetcode.com/problems/kth-smallest-element-in-a-bst/)
- [GFG – Check for BST](https://www.geeksforgeeks.org/problems/check-for-bst/1)
