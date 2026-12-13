---
title: Binary Tree Traversals (Preorder, Inorder, Postorder)
slug: binary-tree-traversals
difficulty: Easy
order: 1
patterns: [tree, dfs, stack, recursion]
companies: [Amazon, Microsoft, Google, Adobe]
leetcode: https://leetcode.com/problems/binary-tree-inorder-traversal/
visualizer: tree-traversal
---

## Problem

Given the `root` of a binary tree, return the values of its nodes in **preorder**, **inorder** and
**postorder**. (LeetCode splits this into three problems:
[144 Preorder](https://leetcode.com/problems/binary-tree-preorder-traversal/),
[94 Inorder](https://leetcode.com/problems/binary-tree-inorder-traversal/),
[145 Postorder](https://leetcode.com/problems/binary-tree-postorder-traversal/).)

- **Preorder**: Node → Left → Right
- **Inorder**: Left → Node → Right
- **Postorder**: Left → Right → Node

Solve each **recursively** and then **iteratively** with an explicit stack.

## Examples

```text
Input:  root = [1,2,3,4,5,null,6]

             1
           /   \
          2     3
         / \     \
        4   5     6

Output:
  preorder  = [1,2,4,5,3,6]
  inorder   = [4,2,5,1,3,6]
  postorder = [4,5,2,6,3,1]
```

```text
Input:  root = [1,null,2,3]

        1
         \
          2
         /
        3

Output:
  preorder  = [1,2,3]
  inorder   = [1,3,2]
  postorder = [3,2,1]
```

```text
Input:  root = []
Output: [] for all three
```

## Constraints

- Number of nodes in `[0, 100]`
- `-100 <= Node.val <= 100`
- Follow-up: recursion is trivial — can you do it iteratively?

## Intuition

All three traversals are the **same walk** around the tree (a DFS that goes as deep as possible
before backtracking). The only difference is **when you write down the node**:

```text
            1
          /   \
         2     3        Each node is "touched" 3 times by the walk:
        / \     \         - on the way down (pre)
       4   5     6        - between left and right (in)
                          - on the way back up (post)
```

Recursion is natural because a tree is recursive: a node + a left tree + a right tree.
Iteratively, the call stack is replaced by an explicit `stack<TreeNode*>`.

## Approach 1: Brute Force

The recursive solution *is* the baseline here:

```cpp
void pre(TreeNode* n, vector<int>& out) {
    if (!n) return;
    out.push_back(n->val); pre(n->left, out); pre(n->right, out);
}
```

- **Time O(n)**, **Space O(h)** recursion stack (O(n) for a skewed tree — stack-overflow risk
  for very deep trees).

## Approach 2: Optimal

Iterative versions (same O(n) time but no recursion-depth limit):

1. **Preorder**: push root. Loop: pop `n`, visit it, push `n->right` then `n->left` (left is
   pushed last so it is processed first).
2. **Inorder**:
   1. `cur = root`. While `cur` or stack non-empty:
   2. Push `cur` and move `cur = cur->left` until null (go all the way left).
   3. Pop → visit → `cur = popped->right`.
3. **Postorder** (two-step trick): do a modified preorder **Node → Right → Left** (push left
   before right), then **reverse** the result → Left → Right → Node.

## Dry Run

Iterative **inorder** on Example 1:

| step | action | stack (bottom→top) | cur | output |
|---|---|---|---|---|
| 1 | push 1, go left | 1 | 2 | |
| 2 | push 2, go left | 1 2 | 4 | |
| 3 | push 4, go left | 1 2 4 | null | |
| 4 | pop 4, visit, cur = 4.right | 1 2 | null | 4 |
| 5 | pop 2, visit, cur = 2.right | 1 | 5 | 4 2 |
| 6 | push 5, go left | 1 5 | null | |
| 7 | pop 5, visit, cur = 5.right | 1 | null | 4 2 5 |
| 8 | pop 1, visit, cur = 1.right | — | 3 | 4 2 5 1 |
| 9 | push 3, go left | 3 | null | |
| 10 | pop 3, visit, cur = 3.right | — | 6 | 4 2 5 1 3 |
| 11 | push 6, go left, pop 6, visit | — | null | 4 2 5 1 3 6 |

## Complexity

- **Time: O(n)** — each node is pushed and popped exactly once.
- **Space: O(h)** — the stack holds at most one root-to-leaf path (inorder) / O(n) worst case.
  The postorder reverse trick also uses an O(n) output vector (which we need anyway).

## Edge Cases

- Empty tree → return empty vectors (check `root == nullptr` before pushing).
- Single node → all three traversals = `[val]`.
- Left-skewed / right-skewed trees (linked-list shape) → stack depth n.
- Negative values — no special handling needed.

## Follow-ups & Interview Tips

- **Morris traversal**: inorder in O(1) extra space by threading predecessor pointers.
- **True one-stack postorder** (without reversing): track `lastVisited` to know whether you're
  coming back from the right child.
- Know which traversal fits which job: preorder = serialize/copy, inorder = BST sorted order,
  postorder = delete/compute heights.
- Given two traversals (pre + in) you can rebuild the tree — a common follow-up (LC 105).

## Related Problems

- [Binary Tree Preorder Traversal](https://leetcode.com/problems/binary-tree-preorder-traversal/)
- [Binary Tree Postorder Traversal](https://leetcode.com/problems/binary-tree-postorder-traversal/)
- [Construct Binary Tree from Preorder and Inorder Traversal](https://leetcode.com/problems/construct-binary-tree-from-preorder-and-inorder-traversal/)
- [N-ary Tree Preorder Traversal](https://leetcode.com/problems/n-ary-tree-preorder-traversal/)
- [GFG – Tree Traversals](https://www.geeksforgeeks.org/tree-traversals-inorder-preorder-and-postorder/)
