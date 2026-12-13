---
title: Diameter of Binary Tree
slug: diameter-of-binary-tree
difficulty: Easy
order: 4
patterns: [tree, dfs, bottom-up, global-answer]
companies: [Meta, Amazon, Google, Microsoft, Bloomberg]
leetcode: https://leetcode.com/problems/diameter-of-binary-tree/
---

## Problem

Given the `root` of a binary tree, return the length of its **diameter** — the length of the
**longest path between any two nodes**. The length of a path is the number of **edges** in it.
The path may or may not pass through the root.

## Examples

```text
Input:  root = [1,2,3,4,5]

            1
           / \
          2   3
         / \
        4   5

Output: 3
Explanation: Path 4 -> 2 -> 1 -> 3 (or 5 -> 2 -> 1 -> 3) has 3 edges.
```

```text
Input:  root = [1,2]
Output: 1
```

```text
Input: a tree where the longest path does NOT pass through the root

            1
           /
          2
         / \
        3   4
       /     \
      5       6

Output: 4   (5 -> 3 -> 2 -> 4 -> 6)
```

## Constraints

- Number of nodes in `[1, 10^4]`
- `-100 <= Node.val <= 100`

## Intuition

Any path in a tree has a single **highest node** (the "turning point"). If we fix that node,
the longest path turning there goes **down the deepest branch on the left** and **down the
deepest branch on the right**:

```text
longest path turning at node = height(left) + height(right)     (heights measured in nodes)
```

So the diameter = max over all nodes of `height(left) + height(right)`.

The naive way calls `height()` at every node → O(n^2). The trick: we are **already computing
heights recursively**; while each call returns its height to the parent, it can also update a
global `best` with `L + R`. One pass, O(n).

```text
            1     L=2 (via 2), R=1 (via 3)  -> candidate 3   <- best
           / \
          2   3   at 2: L=1, R=1 -> candidate 2
         / \
        4   5
```

## Approach 1: Brute Force

For every node compute `height(left) + height(right)` with a separate height function and take
the max.

- `height` is O(size of subtree); summed over all nodes → **O(n^2)** for a skewed tree.
- Space O(h).

## Approach 2: Optimal

1. Keep a variable `best = 0`.
2. Define `height(node)`:
   1. If `node` is null return 0.
   2. `L = height(node->left)`, `R = height(node->right)`.
   3. `best = max(best, L + R)` — longest path turning at this node (in edges).
   4. Return `1 + max(L, R)` — height in nodes, for the parent to use.
3. Call `height(root)` and return `best`.

## Dry Run

Example 1 (postorder order of returns):

| node | L | R | L + R | best after | returns height |
|---|---|---|---|---|---|
| 4 | 0 | 0 | 0 | 0 | 1 |
| 5 | 0 | 0 | 0 | 0 | 1 |
| 2 | 1 | 1 | 2 | 2 | 2 |
| 3 | 0 | 0 | 0 | 2 | 1 |
| 1 | 2 | 1 | 3 | **3** | 3 |

Answer: **3**.

## Complexity

- **Time: O(n)** — one postorder traversal.
- **Space: O(h)** — recursion stack.

## Edge Cases

- Single node → 0 (no edges).
- Two nodes → 1.
- Longest path not through the root (Example 3) — handled because we check every node.
- Skewed tree of n nodes → diameter n-1.

## Follow-ups & Interview Tips

- Be explicit: "**height returned in nodes**, so `L + R` is directly the number of **edges** on the
  path through this node."
- Same template solves **Binary Tree Maximum Path Sum** (LC 124): return the best single-branch sum
  (clamped at 0) and update a global with `node + leftGain + rightGain`.
- **Longest Univalue Path** (LC 687): only extend a branch if the child has the same value.
- Diameter of a general tree / graph: BFS from any node to the farthest `u`, BFS from `u` to farthest `v` → `dist(u, v)`.
- If you want to avoid a global/member variable, pass `int& best` by reference.

## Related Problems

- [Binary Tree Maximum Path Sum](https://leetcode.com/problems/binary-tree-maximum-path-sum/)
- [Longest Univalue Path](https://leetcode.com/problems/longest-univalue-path/)
- [Balanced Binary Tree](https://leetcode.com/problems/balanced-binary-tree/)
- [Tree Diameter](https://leetcode.com/problems/tree-diameter/)
- [GFG – Diameter of a Binary Tree](https://www.geeksforgeeks.org/problems/diameter-of-binary-tree/1)
