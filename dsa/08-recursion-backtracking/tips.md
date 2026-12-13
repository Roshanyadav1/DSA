---
title: Recursion & Backtracking – Tips & Tricks
type: tips
---

## Tips & Tricks

1. **Template: choose → explore → un-choose.** `cur.push_back(x); dfs(...); cur.pop_back();`. Always undo exactly what you did.
2. **Draw the recursion tree.** The tree's depth = the call stack's depth. Its leaves = number of results, which tells you the complexity.
3. **Subsets vs permutations.** Subsets: start the loop at `start`. Permutations: loop over all elements with a `used[]` array.
4. **Avoid duplicate results.** Sort first, then `if (i > start && a[i] == a[i-1]) continue;`.
5. **Prune early.** Stop as soon as the partial answer can't succeed (sum > target, queen attacked).
6. **Pass by reference.** Pass `cur` by reference and undo the change. Copying at every level adds an O(n) factor.
7. **Grid search.** Mark the cell visited (e.g. `board[r][c] = '#'`) before recursing and restore it after.

> 💡 See also: [General problem-solving tips](../../guides/TIPS_AND_TRICKS.md)
