---
title: Trees – Tips & Tricks
type: tips
---

## Tips & Tricks

1. **Think recursively.** Ask: "If I knew the answer for the left and right subtrees, how would I combine them?"
2. **Pick the traversal.** Preorder: copy or serialize. Inorder: sorted order in a BST. Postorder: needs the children's results first (height, diameter). Level-order: BFS.
3. **Return one value, update a global.** For diameter or max path sum, return the height while updating a global best.
4. **Level order.** Record `int sz = q.size()` at the start of each level, then process exactly `sz` nodes.
5. **Base case.** `if (!root) return 0;` (or nullptr). Nearly every tree bug is a missing null check.
6. **LCA.** If p and q are on different sides, the current node is the LCA. Otherwise go to the side that returned non-null.
7. **Iterative DFS.** Use an explicit stack when the recursion might be too deep (more than about 10⁴ levels).

> 💡 See also: [General problem-solving tips](../../guides/TIPS_AND_TRICKS.md)
