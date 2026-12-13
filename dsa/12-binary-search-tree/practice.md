---
title: Binary Search Tree – Practice Set
type: practice
---

## Easy

| # | Problem | Pattern | Link | Hint |
|---|---|---|---|---|
| 1 | Search in a Binary Search Tree | Descend by comparison | https://leetcode.com/problems/search-in-a-binary-search-tree/ | Go left if smaller, right if larger. |
| 2 | Convert Sorted Array to Binary Search Tree | Middle as root | https://leetcode.com/problems/convert-sorted-array-to-binary-search-tree/ | Recurse on halves. |
| 3 | Range Sum of BST | Pruned DFS | https://leetcode.com/problems/range-sum-of-bst/ | Skip subtrees outside [low, high]. |
| 4 | Minimum Absolute Difference in BST | Inorder + prev | https://leetcode.com/problems/minimum-absolute-difference-in-bst/ | Min diff is between inorder neighbours. |
| 5 | Two Sum IV - Input is a BST | Inorder + two pointers / set | https://leetcode.com/problems/two-sum-iv-input-is-a-bst/ | Inorder gives a sorted array. |
| 6 | Lowest Common Ancestor of a BST | Split point | https://leetcode.com/problems/lowest-common-ancestor-of-a-binary-search-tree/ | First node between p and q. |
| 7 | GFG – Minimum element in BST | Leftmost node | https://www.geeksforgeeks.org/problems/minimum-element-in-bst/1 | Keep going left. |

## Medium

| # | Problem | Pattern | Link | Hint |
|---|---|---|---|---|
| 1 | Insert into a Binary Search Tree | Recursive insert | https://leetcode.com/problems/insert-into-a-binary-search-tree/ | New node is always a leaf. |
| 2 | Validate Binary Search Tree | Bounds / inorder | https://leetcode.com/problems/validate-binary-search-tree/ | Use long long bounds. |
| 3 | Kth Smallest Element in a BST | Iterative inorder | https://leetcode.com/problems/kth-smallest-element-in-a-bst/ | Stop when count hits k. |
| 4 | Delete Node in a BST | 3-case delete | https://leetcode.com/problems/delete-node-in-a-bst/ | Two children → copy inorder successor. |
| 5 | Binary Search Tree Iterator | Controlled inorder | https://leetcode.com/problems/binary-search-tree-iterator/ | Stack holding the left spine. |
| 6 | Construct BST from Preorder Traversal | Upper bound recursion | https://leetcode.com/problems/construct-binary-search-tree-from-preorder-traversal/ | Pass an upper limit; consume preorder index. |
| 7 | Trim a Binary Search Tree | Bounds recursion | https://leetcode.com/problems/trim-a-binary-search-tree/ | If node < low, answer is trim(right). |
| 8 | Inorder Successor in BST (GFG) | Descend with candidate | https://www.geeksforgeeks.org/problems/inorder-successor-in-bst/1 | When going left, current node is a candidate. |

## Hard

| # | Problem | Pattern | Link | Hint |
|---|---|---|---|---|
| 1 | Recover Binary Search Tree | Inorder anomalies | https://leetcode.com/problems/recover-binary-search-tree/ | Find the two out-of-order nodes, swap values. |
| 2 | Count of Smaller Numbers After Self | BST / BIT / merge sort | https://leetcode.com/problems/count-of-smaller-numbers-after-self/ | Augment nodes with left-subtree size. |
| 3 | Maximum Sum BST in Binary Tree | Postorder info tuple | https://leetcode.com/problems/maximum-sum-bst-in-binary-tree/ | Return (isBST, min, max, sum). |
| 4 | Closest Binary Search Tree Value II | Two stacks (pred/succ) | https://leetcode.com/problems/closest-binary-search-tree-value-ii/ | Merge predecessors and successors. |
| 5 | Serialize and Deserialize BST | Preorder + bounds | https://leetcode.com/problems/serialize-and-deserialize-bst/ | No null markers needed for a BST. |
| 6 | Contains Duplicate III | Ordered set window | https://leetcode.com/problems/contains-duplicate-iii/ | `set::lower_bound(x - t)` in a sliding window. |

## Revision Plan

| Day | What to do |
|---|---|
| Day 1 | Search, Insert, Convert Sorted Array, Range Sum. Write insert/delete from memory. |
| Day 3 | Validate BST (both methods), Kth Smallest, LCA of BST, Delete Node. |
| Day 7 | BST Iterator, Construct from Preorder, Trim BST, Recover BST. |
| Day 21 | Timed: Delete Node (15 min) + Maximum Sum BST (35 min). Re-derive set/map lower_bound tricks. |
