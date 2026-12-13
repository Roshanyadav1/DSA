---
title: "Morris inorder traversal"
number: 171
slug: 171-morris-inorder-traversal
level: Advanced
difficulty: Medium
patterns: [morris-traversal, threaded-tree]
link: https://www.geeksforgeeks.org/dsa/inorder-tree-traversal-without-recursion-and-without-stack/
---

## Problem

Return the inorder traversal of a binary tree using **O(1) extra space**: no recursion and no stack. You may modify the tree temporarily, but it must be restored by the end.

- **Input:** the root of a binary tree.
- **Output:** the values in inorder. The tree is unchanged afterwards.

## Example

```text
Input:  root = [1,2,3,4,5,null,6]

             1
           /   \
          2     3
         / \     \
        4   5     6

Output: [4,2,5,1,3,6]
```

## Approach

A stack exists only to remember **"where do I go back to after finishing the left subtree?"** The answer is always: the node whose **inorder predecessor** you just visited. That predecessor is the rightmost node of the left subtree, and its `right` pointer is null. Morris borrows that null pointer as a **temporary thread** back to the current node.

At node `cur`:
- **No left child:** visit `cur` and go right. The right pointer may be a thread that leads back up.
- **Has a left child:** find the predecessor `pre`, the rightmost node in `cur->left`.
  - If `pre->right == null`, this is the first arrival. Create the thread `pre->right = cur` and go left.
  - If `pre->right == cur`, this is the second arrival, so the left side is done. Remove the thread, visit `cur`, and go right.

1. `cur = root`. Loop while `cur` is not null, applying the rules above.
2. Every thread is created once and removed once, so the tree ends up restored.

## Dry Run

| cur | Left? | pre | Action | Output |
|---|---|---|---|---|
| 1 | yes | 5 | thread 5 to 1, go left | |
| 2 | yes | 4 | thread 4 to 2, go left | |
| 4 | no | - | visit, go right (thread to 2) | 4 |
| 2 | yes | 4 (thread) | unthread, visit, go right | 4,2 |
| 5 | no | - | visit, go right (thread to 1) | 4,2,5 |
| 1 | yes | 5 (thread) | unthread, visit, go right | 4,2,5,1 |
| 3 | no | - | visit, go right | 4,2,5,1,3 |
| 6 | no | - | visit, cur = null | 4,2,5,1,3,6 |

## Complexity

- **Time:** O(n). Each edge is walked at most about 3 times while finding predecessors, so the total is still linear.
- **Space:** O(1) extra (not counting the output).

## Edge Cases

- Empty tree gives `[]`.
- A right-skewed tree: there are no left children, so no threads at all.
- A left-skewed tree: every node gets a thread on the way down.
- Breaking out early (as in kth smallest) leaves threads behind. Either finish the loop or clean up.

## Tips & Tricks

- Recognize it: "O(1) space traversal", "without stack or recursion", and recover BST (#175) or kth smallest (#172) in O(1) space.
- Memory hook: **"first visit, build the bridge; second visit, burn the bridge and print"**.
- The predecessor search must stop at `pre->right == cur`. Otherwise it loops forever through the thread.
- Morris **preorder** is the same, except you visit `cur` when **creating** the thread instead of when removing it.
- Not thread-safe while running, since it mutates the tree.

## Interview Follow-ups

- Morris preorder traversal.
- Recover a BST (#175) in O(1) space.
- Kth smallest in a BST in O(1) space (#172).
- Why is it O(n) and not O(n log n)? Each edge of each left subtree's right spine is walked twice.
