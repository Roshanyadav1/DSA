---
title: "Recover BST with swapped nodes"
number: 175
slug: 175-recover-bst-with-swapped-nodes
level: Advanced
difficulty: Medium
patterns: [bst, inorder, morris-traversal]
link: https://leetcode.com/problems/recover-binary-search-tree/
---

## Problem

Exactly **two nodes** of a BST had their values swapped by mistake. Restore the BST **without changing its structure**, by swapping the two values back.

- **Input:** the root of the corrupted BST.
- **Output:** nothing. The tree is fixed in place.

## Example

```text
Input:  root = [3,1,4,null,null,2]         Output: [2,1,4,null,null,3]

            3                                  2
           / \                                / \
          1   4            ==>               1   4
             /                                  /
            2                                  3

Inorder before: 1 3 2 4   (3 and 2 are out of place)
```

## Approach

The inorder of a valid BST is **strictly increasing**. Swapping two values creates **"drops"** where `prev->val > cur->val`:

- **Non-adjacent swap** (e.g. `1 [5] 3 4 [2] 6`): there are two drops, `5>3` and `4>2`. The wrong nodes are the **first node of the first drop** (5) and the **second node of the second drop** (2).
- **Adjacent swap** (e.g. `1 3 2 4`): there is only one drop, `3>2`. The wrong nodes are both of its nodes.

One rule covers both cases. On the **first** drop set `first = prev` and `second = cur`. On a later drop, update only `second = cur`. Finally `swap(first->val, second->val)`.

- **Brute force:** copy the inorder values, sort them, and write them back in inorder. That is O(n log n) time and O(n) space.

1. Iterative inorder, tracking `prev`.
2. If `prev && prev->val > cur->val`: if `first` is null, set `first = prev`. Always set `second = cur`.
3. After the traversal, swap the values of `first` and `second`.

## Dry Run

Inorder `1 3 2 4`:

| cur | prev | Drop? | first | second |
|---|---|---|---|---|
| 1 | - | - | - | - |
| 3 | 1 | no | - | - |
| 2 | 3 | **yes** | 3 | 2 |
| 4 | 2 | no | 3 | 2 |

Swap 3 and 2. The inorder becomes `1 2 3 4`.

## Complexity

- **Time:** O(n). One inorder pass.
- **Space:** O(h) for the stack. **O(1)** with Morris inorder (#171), which is the LeetCode follow-up.

## Edge Cases

- Adjacent swap: only one drop, so `second` must already be set at the first drop.
- The root is one of the swapped nodes. Nothing special happens, because only values move.
- A two-node tree.
- Negative values or `INT_MIN`: compare node pointers, not a sentinel value.

## Tips & Tricks

- "Two nodes swapped", "sorted except two elements": think **inorder drops**. It is the same as fixing a sorted array with one swap.
- Memory hook: **"first = left side of the first drop, second = right side of the last drop"**.
- Common mistake: setting `second` only on the second drop. That misses the adjacent case.
- Swap **values**, not nodes. Relinking pointers is unnecessary and error-prone.

## Interview Follow-ups

- Solve it in O(1) space with Morris traversal (#171).
- Validate a BST (LC 98), the same `prev` check.
- What if more than two nodes are misplaced? Sort the inorder values and rewrite them.
- Find the minimum number of swaps to turn a binary tree into a BST (GFG).
