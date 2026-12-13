---
title: "Kth smallest element in BST"
number: 172
slug: 172-kth-smallest-element-in-bst
level: Advanced
related: dsa/12-binary-search-tree/problems/03-kth-smallest-in-bst
difficulty: Medium
patterns: [bst, inorder, stack]
link: https://leetcode.com/problems/kth-smallest-element-in-a-bst/
---

> 📖 Full deep-dive with more approaches: [Kth Smallest Element in a BST](../../../dsa/12-binary-search-tree/problems/03-kth-smallest-in-bst/)

## Problem

Given the `root` of a binary search tree and an integer `k` (1-indexed, `1 <= k <= n`), return the **k-th smallest** value in the tree.

- **Input:** a BST root and `k`.
- **Output:** an integer.

## Example

```text
Input:  root = [5,3,6,2,4,null,null,1], k = 3

            5
           / \
          3   6
         / \
        2   4
       /
      1

Sorted: 1 2 3 4 5 6  ->  3rd is 3
Output: 3
```

## Approach

**Inorder traversal of a BST visits the values in sorted order.** So the k-th node popped in an iterative inorder (#152) is the answer, and you can **stop right there** without visiting the rest of the tree.

- **Brute force:** collect the full inorder into an array and return `arr[k-1]`. That is O(n) time and O(n) space.

1. Run the iterative inorder: push the left spine, then pop.
2. Decrement `k` on every pop. When it hits 0, return that node's value.
3. Otherwise move to the popped node's right child and repeat.

## Dry Run

k = 3:

| Pop | k after | Stack after pop | Next |
|---|---|---|---|
| (push 5,3,2,1) | 3 | [5,3,2,1] | |
| 1 | 2 | [5,3,2] | right = null |
| 2 | 1 | [5,3] | right = null |
| 3 | **0** | [5] | return **3** |

## Complexity

- **Time:** O(h + k). Descending the left spine costs h, then there are k pops.
- **Space:** O(h) for the stack. Morris inorder (#171) brings it down to O(1).

## Edge Cases

- `k = 1` gives the minimum (the leftmost node). `k = n` gives the maximum.
- A skewed BST: h = n, so the cost is O(n).
- Duplicates (if allowed) count as separate positions in the sorted order.

## Tips & Tricks

- "BST" plus "kth", "sorted", "rank", or "median" means **think inorder**.
- Prefer the iterative version. Its early `return` is much cleaner than threading a counter through recursion.
- Kth **largest**: use reverse inorder (right, node, left).
- Common mistake: a recursive counter passed by value, so the decrement never propagates. Pass it by reference.

## Interview Follow-ups

- The BST is modified often and kth is queried often: store `leftSize` in every node and walk down in O(h).
- Kth largest in a BST (reverse inorder).
- Do it in O(1) extra space with Morris traversal (#171).
- Find the median of a BST.
