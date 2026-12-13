---
title: Binary Search Tree – Tips & Tricks
type: tips
---

## Tips & Tricks

1. **Inorder = sorted.** Many BST problems become "inorder traversal + array logic".
2. **Validate with bounds.** Pass `(low, high)` down the recursion. Checking only the parent isn't enough! Use `long long` bounds.
3. **Kth smallest.** Do an inorder traversal and stop after k nodes, so you don't visit the whole tree.
4. **LCA in a BST.** If both values are smaller, go left. If both are bigger, go right. Otherwise the current node is the answer.
5. **Search is O(h).** h is O(log n) when the tree is balanced and O(n) when it's skewed. Mention this in interviews.
6. **Insert.** Walk down as if searching and attach the new node at the null spot you reach.

> 💡 See also: [General problem-solving tips](../../guides/TIPS_AND_TRICKS.md)
