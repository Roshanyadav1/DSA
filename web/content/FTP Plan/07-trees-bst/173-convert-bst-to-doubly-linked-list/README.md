---
title: "Convert BST to doubly linked list"
number: 173
slug: 173-convert-bst-to-doubly-linked-list
level: Advanced
difficulty: Medium
patterns: [bst, inorder, linked-list]
link: https://www.geeksforgeeks.org/problems/binary-tree-to-dll/1
---

## Problem

Convert a BST **in place** into a **sorted doubly linked list**. Reuse the nodes: `left` becomes `prev` and `right` becomes `next`. Return the head (the smallest node). The order of the list is the **inorder** order of the tree.

- **Input:** the root of a BST (or any binary tree, where the inorder order is used).
- **Output:** the head of the doubly linked list.

## Example

```text
Input:  root = [10,5,20,3,7,null,30]

            10
           /  \
          5    20
         / \     \
        3   7     30

Output: null <- 3 <-> 5 <-> 7 <-> 10 <-> 20 <-> 30 -> null
```

## Approach

Inorder visits nodes in sorted order, which is exactly the list order. Keep a pointer `prev` to the **last node already linked**. When you visit `cur`, connect `prev->right = cur` and `cur->left = prev`, then set `prev = cur`. The first visited node (`prev == null` at that moment) is the head.

Rewiring `cur->left` is safe because inorder has **already finished** `cur`'s left subtree. Rewiring `prev->right` is safe because `prev`'s right subtree is already finished too, since `prev` is `cur`'s inorder predecessor.

- **Brute force:** collect the nodes into a vector via inorder, then link neighbors. That is O(n) time but O(n) extra space.

1. Inorder DFS with `prev` and `head` held by reference.
2. At visit: if `prev` is null, `head = cur`. Otherwise `prev->right = cur` and `cur->left = prev`.
3. Set `prev = cur`. For a **circular** list (LC 426), link `head` and the final `prev` at the end.

## Dry Run

| Visit | prev before | Link made | head |
|---|---|---|---|
| 3 | null | - | 3 |
| 5 | 3 | 3 <-> 5 | 3 |
| 7 | 5 | 5 <-> 7 | 3 |
| 10 | 7 | 7 <-> 10 | 3 |
| 20 | 10 | 10 <-> 20 | 3 |
| 30 | 20 | 20 <-> 30 | 3 |

## Complexity

- **Time:** O(n). One inorder pass.
- **Space:** O(h) recursion. The list reuses the nodes, so no new memory is needed.

## Edge Cases

- Empty tree gives a null head.
- A single node: the head, with `left = right = null`.
- Skewed trees work fine, with recursion depth n.
- Circular variant: after the traversal, `head->left = prev` and `prev->right = head`.

## Tips & Tricks

- Recognize it: "flatten into a sorted list in place" means **inorder plus a `prev` pointer**.
- The same `prev` trick validates a BST (`prev->val < cur->val`) and recovers a swapped BST (#175).
- Common mistake: passing `prev` by value. Every frame needs to see the updated pointer, so use a reference or a member.
- Print the list both forwards and backwards when testing, to catch a missing `left` link.

## Interview Follow-ups

- Circular doubly linked list (LC 426, premium).
- Flatten a binary tree to a linked list in **preorder** (LC 114).
- The reverse: convert a sorted DLL back into a balanced BST in O(n) (GFG).
- Merge two BSTs: convert both to lists, merge them, rebuild.
