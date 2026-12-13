---
title: Binary Trees – Practice Set
type: practice
---

## Easy

| # | Problem | Pattern | Link | Hint |
|---|---|---|---|---|
| 1 | Binary Tree Inorder Traversal | DFS / stack | https://leetcode.com/problems/binary-tree-inorder-traversal/ | Go left as far as possible, visit, then go right. |
| 2 | Maximum Depth of Binary Tree | Bottom-up | https://leetcode.com/problems/maximum-depth-of-binary-tree/ | `1 + max(depth(L), depth(R))`. |
| 3 | Invert Binary Tree | Recursion | https://leetcode.com/problems/invert-binary-tree/ | Swap children at every node. |
| 4 | Same Tree | Two-tree recursion | https://leetcode.com/problems/same-tree/ | Both null → true; one null → false. |
| 5 | Symmetric Tree | Mirror recursion | https://leetcode.com/problems/symmetric-tree/ | Compare `a->left` with `b->right`. |
| 6 | Diameter of Binary Tree | Height + global max | https://leetcode.com/problems/diameter-of-binary-tree/ | Longest path through a node = L + R. |
| 7 | Balanced Binary Tree | Height with sentinel | https://leetcode.com/problems/balanced-binary-tree/ | Return -1 as soon as a subtree is unbalanced. |
| 8 | Path Sum | Top-down | https://leetcode.com/problems/path-sum/ | Subtract node value, check at leaves. |

## Medium

| # | Problem | Pattern | Link | Hint |
|---|---|---|---|---|
| 1 | Binary Tree Level Order Traversal | BFS | https://leetcode.com/problems/binary-tree-level-order-traversal/ | Snapshot `q.size()` per level. |
| 2 | Binary Tree Right Side View | BFS / DFS | https://leetcode.com/problems/binary-tree-right-side-view/ | Last node of each level. |
| 3 | Binary Tree Zigzag Level Order Traversal | BFS + flag | https://leetcode.com/problems/binary-tree-zigzag-level-order-traversal/ | Reverse every other level. |
| 4 | Lowest Common Ancestor of a Binary Tree | Bottom-up | https://leetcode.com/problems/lowest-common-ancestor-of-a-binary-tree/ | If both sides return non-null, current node is the LCA. |
| 5 | Construct Binary Tree from Preorder and Inorder | Divide & conquer | https://leetcode.com/problems/construct-binary-tree-from-preorder-and-inorder-traversal/ | Preorder[0] is root; split inorder at it. |
| 6 | Count Good Nodes in Binary Tree | Top-down max | https://leetcode.com/problems/count-good-nodes-in-binary-tree/ | Pass the max seen on the path. |
| 7 | Path Sum II | Backtracking on tree | https://leetcode.com/problems/path-sum-ii/ | Push, recurse, pop. |
| 8 | Flatten Binary Tree to Linked List | Reverse postorder | https://leetcode.com/problems/flatten-binary-tree-to-linked-list/ | Process right, left, node with a `prev` pointer. |

## Hard

| # | Problem | Pattern | Link | Hint |
|---|---|---|---|---|
| 1 | Binary Tree Maximum Path Sum | Bottom-up + global | https://leetcode.com/problems/binary-tree-maximum-path-sum/ | Return best single-branch gain, clamp negatives to 0. |
| 2 | Serialize and Deserialize Binary Tree | Preorder with nulls | https://leetcode.com/problems/serialize-and-deserialize-binary-tree/ | Write `#` for null so structure is unique. |
| 3 | Vertical Order Traversal of a Binary Tree | BFS + sorting | https://leetcode.com/problems/vertical-order-traversal-of-a-binary-tree/ | Track (col, row, val) and sort. |
| 4 | Binary Tree Cameras | Greedy postorder states | https://leetcode.com/problems/binary-tree-cameras/ | States: covered / has camera / needs cover. |
| 5 | Burn a Binary Tree / Amount of Time for Binary Tree to Be Infected | Tree → graph BFS | https://leetcode.com/problems/amount-of-time-for-binary-tree-to-be-infected/ | Add parent pointers, then BFS. |
| 6 | Maximum Width of Binary Tree | BFS with indices | https://leetcode.com/problems/maximum-width-of-binary-tree/ | Index children 2i, 2i+1; normalize per level. |

## Revision Plan

| Day | What to do |
|---|---|
| Day 1 | All Easy problems. Write recursive and iterative traversals from memory. |
| Day 3 | Level Order, Right Side View, Zigzag, LCA. Re-do Diameter and Balanced without notes. |
| Day 7 | Construct from Preorder+Inorder, Path Sum II, Flatten. Attempt Max Path Sum. |
| Day 21 | Timed: Serialize/Deserialize (40 min) + one random Medium (20 min). Explain top-down vs bottom-up for each. |
