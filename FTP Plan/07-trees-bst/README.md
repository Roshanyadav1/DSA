---
title: Trees & BST
slug: trees-bst
order: 7
summary: Traversals, bottom-up recursion, views, construction and BST-ordered tricks, which together cover almost every binary tree interview question.
---

## Overview

Tree problems look endless, but nearly all of them reuse a handful of templates. This section trains you to recognize which template a question needs:

- **DFS traversals (pre, in, post):** the order in which you visit a node relative to its children. Preorder copies and serializes, inorder sorts a BST, and postorder computes bottom-up.
- **BFS level order:** a queue with a frozen `q.size()` per round. Used for levels, zigzag, depth, and side views.
- **Bottom-up recursion ("ask both children, combine"):** height, balanced check, diameter, max path sum. Often it **returns one value and records another** in a global answer.
- **Horizontal distance (`hd`):** vertical order, top view, and bottom view tag every node with a column.
- **Divide and conquer construction:** preorder picks the root, inorder splits the range. Null markers make one traversal unique.
- **BST order:** inorder is sorted, so use it for kth smallest, recover swapped nodes, and DLL conversion. Value bounds let you prune whole subtrees (range sum).
- **O(1)-space traversal:** Morris threading.

## Problems

| # | Problem | Level | Difficulty | Pattern | Animated |
|---|---|---|---|---|---|
| 151 | [Level order traversal](./151-level-order-traversal/) | Basic | Medium | bfs, queue | ▶ |
| 152 | [Inorder traversal](./152-inorder-traversal/) | Basic | Easy | dfs, stack | ▶ |
| 153 | [Preorder traversal](./153-preorder-traversal/) | Basic | Easy | dfs, stack | ▶ |
| 154 | [Postorder traversal](./154-postorder-traversal/) | Basic | Easy | dfs, stack | ▶ |
| 155 | [Height of binary tree](./155-height-of-binary-tree/) | Basic | Easy | dfs, recursion | |
| 156 | [Count nodes of tree](./156-count-nodes-of-tree/) | Basic | Easy | dfs, binary-search | |
| 157 | [Check if two trees are identical](./157-check-if-two-trees-are-identical/) | Basic | Easy | dfs, recursion | |
| 158 | [Mirror of a binary tree](./158-mirror-of-a-binary-tree/) | Basic | Easy | dfs, recursion | |
| 159 | [Diameter of binary tree](./159-diameter-of-binary-tree/) | Basic | Easy | bottom-up, global-answer | |
| 160 | [Maximum depth of binary tree](./160-maximum-depth-of-binary-tree/) | Basic | Easy | dfs, bfs | |
| 161 | [Lowest common ancestor (LCA)](./161-lowest-common-ancestor/) | Intermediate | Medium | dfs, bottom-up | |
| 162 | [Check if tree is balanced](./162-check-if-tree-is-balanced/) | Intermediate | Easy | dfs, bottom-up | |
| 163 | [Boundary traversal](./163-boundary-traversal/) | Intermediate | Medium | dfs, tree-traversal | |
| 164 | [Vertical order traversal](./164-vertical-order-traversal/) | Intermediate | Hard | bfs, hashing, sorting | |
| 165 | [Zigzag level order traversal](./165-zigzag-level-order-traversal/) | Intermediate | Medium | bfs, queue | |
| 166 | [Top view of binary tree](./166-top-view-of-binary-tree/) | Intermediate | Medium | bfs, hashing | |
| 167 | [Bottom view of binary tree](./167-bottom-view-of-binary-tree/) | Intermediate | Medium | bfs, hashing | |
| 168 | [Maximum path sum in binary tree](./168-maximum-path-sum-in-binary-tree/) | Intermediate | Hard | bottom-up, global-answer | |
| 169 | [Serialize and deserialize a tree](./169-serialize-and-deserialize-a-tree/) | Intermediate | Hard | dfs, design | |
| 170 | [Build tree from inorder & preorder](./170-build-tree-from-inorder-and-preorder/) | Intermediate | Medium | divide-and-conquer, hashing | |
| 171 | [Morris inorder traversal](./171-morris-inorder-traversal/) | Advanced | Medium | morris-traversal | |
| 172 | [Kth smallest element in BST](./172-kth-smallest-element-in-bst/) | Advanced | Medium | bst, inorder | |
| 173 | [Convert BST to doubly linked list](./173-convert-bst-to-doubly-linked-list/) | Advanced | Medium | bst, inorder, linked-list | |
| 174 | [Range sum of BST](./174-range-sum-of-bst/) | Advanced | Easy | bst, pruning | |
| 175 | [Recover BST with swapped nodes](./175-recover-bst-with-swapped-nodes/) | Advanced | Medium | bst, inorder | |

## Study Order & Tips

**Suggested order:**

1. **Traversals:** 153 → 152 → 154 → 151. Learn both the recursive and iterative forms.
2. **Simple recursion:** 155 → 160 → 156 → 157 → 158.
3. **Bottom-up with a global answer:** 162 → 159 → 168 → 161.
4. **BFS variants and columns:** 165 → 166 → 167 → 164 → 163.
5. **Construction:** 170 → 169.
6. **BST and space tricks:** 172 → 174 → 173 → 175 → 171.

**Tips:**

- Before coding, ask: **"does a node need its children's answers (postorder), or does it pass information down (preorder or parameters)?"**
- "Return one thing, record another": diameter and max path sum return a **single arm** to the parent but update the answer with **both arms**.
- For BFS by levels, always read `int sz = q.size()` **before** the inner loop.
- **Top view keeps the first node per column, bottom view keeps the last.** Use BFS so that "first" means "highest".
- In any BST problem, start from **"inorder is sorted"** and **"which subtree can I skip?"**.
- A single traversal does not identify a tree. Use **null markers** (169) or **two traversals including inorder** (170).
- Settle the conventions up front: height in nodes or edges, diameter in edges or nodes, tie-breaks in vertical order.
- Recursion depth equals tree height. For a skewed tree with about 10^5 nodes, prefer iterative BFS, an explicit stack, or Morris.
