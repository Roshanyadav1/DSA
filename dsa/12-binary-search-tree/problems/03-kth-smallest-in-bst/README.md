---
title: Kth Smallest Element in a BST
slug: kth-smallest-in-bst
difficulty: Medium
order: 3
patterns: [bst, inorder, stack]
companies: [Amazon, Google, Uber, Meta, Oracle]
leetcode: https://leetcode.com/problems/kth-smallest-element-in-a-bst/
---

## Problem

Given the `root` of a BST and an integer `k`, return the **k-th smallest** value (1-indexed)
among all node values.

## Examples

```text
Input:  root = [3,1,4,null,2], k = 1

        3
       / \
      1   4
       \
        2

Output: 1
Explanation: sorted values are 1 2 3 4 -> 1st is 1.
```

```text
Input:  root = [5,3,6,2,4,null,null,1], k = 3

            5
           / \
          3   6
         / \
        2   4
       /
      1

Output: 3
Explanation: sorted values are 1 2 3 4 5 6 -> 3rd is 3.
```

## Constraints

- Number of nodes `n` in `[1, 10^4]`
- `1 <= k <= n`
- `0 <= Node.val <= 10^4`

## Intuition

"k-th smallest" + "BST" → **inorder traversal visits values in sorted order**. So the k-th node
visited by an inorder traversal is the answer. We don't even need to finish the traversal — stop
as soon as we've visited k nodes.

The **iterative** inorder is ideal here because stopping early is natural (just `return`), and it
only ever goes as deep as needed: total work O(h + k).

```text
inorder of example 2:  1 -> 2 -> 3 -> 4 -> 5 -> 6
                       k=1  k=2  k=3 STOP
```

## Approach 1: Brute Force

Traverse the whole tree (any order), dump values into an array, sort it, return `arr[k-1]`.

- **Time O(n log n)**, **Space O(n)**. Ignores the BST property entirely.
- (Slightly better: full inorder into an array — O(n) time, O(n) space, no sort.)

## Approach 2: Optimal

Iterative inorder with early stop:

1. `cur = root`, empty stack.
2. Loop:
   1. While `cur` is not null: push `cur`, move `cur = cur->left`.
   2. Pop `node` from the stack — this is the next smallest value.
   3. Decrement `k`. If `k == 0`, return `node->val`.
   4. `cur = node->right`.

## Dry Run

Example 2, `k = 3`:

| step | action | stack (bottom→top) | k after visit | visited |
|---|---|---|---|---|
| 1 | push 5, 3, 2, 1 (go left) | 5 3 2 1 | 3 | |
| 2 | pop 1, visit | 5 3 2 | 2 | 1 |
| 3 | 1.right null; pop 2, visit | 5 3 | 1 | 1 2 |
| 4 | 2.right null; pop 3, visit | 5 | **0 → return 3** | 1 2 3 |

## Complexity

- **Time: O(h + k)** — we descend one left spine (h) and visit k nodes. Worst case O(n).
- **Space: O(h)** — the stack.

## Edge Cases

- `k = 1` → the leftmost node (minimum).
- `k = n` → the rightmost node (maximum); traverses everything.
- Skewed tree → stack depth up to n.
- Single node, `k = 1` → root value.

## Follow-ups & Interview Tips

- **Frequent inserts/deletes + many queries?** Augment each node with `leftSize` (size of its left
  subtree). At a node: if `k == leftSize + 1` → it's this node; if `k <= leftSize` → go left;
  else go right with `k -= leftSize + 1`. **O(h)** per query. This is LeetCode's official follow-up.
- **Kth largest**: reverse inorder (Right, Node, Left).
- **Recursive version**: pass `k` by reference and a result variable; stop recursing once found.
- Morris traversal gives O(1) extra space.

## Related Problems

- [Binary Search Tree Iterator](https://leetcode.com/problems/binary-search-tree-iterator/)
- [Kth Largest Element in an Array](https://leetcode.com/problems/kth-largest-element-in-an-array/)
- [Second Minimum Node In a Binary Tree](https://leetcode.com/problems/second-minimum-node-in-a-binary-tree/)
- [GFG – k-th smallest element in BST](https://www.geeksforgeeks.org/problems/find-k-th-smallest-element-in-bst/1)
