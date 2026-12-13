---
title: Maximum Depth of Binary Tree
slug: maximum-depth
difficulty: Easy
order: 2
patterns: [tree, dfs, bfs, recursion]
companies: [Amazon, LinkedIn, Microsoft, Apple, Google]
leetcode: https://leetcode.com/problems/maximum-depth-of-binary-tree/
---

## Problem

Given the `root` of a binary tree, return its **maximum depth** — the number of **nodes** on the
longest path from the root down to the farthest leaf.

## Examples

```text
Input:  root = [3,9,20,null,null,15,7]

            3
           / \
          9   20
             /  \
            15   7

Output: 3
Explanation: Longest root-to-leaf path is 3 -> 20 -> 15 (or 3 -> 20 -> 7): 3 nodes.
```

```text
Input:  root = [1,null,2]
Output: 2
```

```text
Input:  root = []
Output: 0
```

## Constraints

- Number of nodes in `[0, 10^4]`
- `-100 <= Node.val <= 100`

## Intuition

Ask "what would I need from my children to answer for myself?" If I know the depth of my left
subtree and of my right subtree, my depth is **one (me) + the bigger of the two**. An empty tree
has depth 0. That's a complete recursive definition:

```text
depth(null) = 0
depth(node) = 1 + max(depth(node.left), depth(node.right))
```

```text
            3            depth = 1 + max(1, 2) = 3
           / \
   (1)    9   20         depth(20) = 1 + max(1, 1) = 2
             /  \
       (1) 15    7 (1)
```

This is the purest example of the **bottom-up** ("return info up") tree pattern.

## Approach 1: Brute Force

Enumerate every root-to-leaf path (DFS keeping a path list) and take the longest length.
Same O(n) time but it copies paths unnecessarily — O(n · h) if you copy, and more code.
Alternatively, BFS counting levels is also O(n) and is a perfectly good second approach:

```cpp
int depth = 0; queue<TreeNode*> q; q.push(root);
while (!q.empty()) { depth++; for (int sz = q.size(); sz > 0; sz--) { /* pop & push kids */ } }
```

## Approach 2: Optimal

Recursive DFS:

1. If `root` is null, return 0.
2. `L = maxDepth(root->left)`.
3. `R = maxDepth(root->right)`.
4. Return `1 + max(L, R)`.

## Dry Run

Example 1 (calls return in postorder):

| call | L | R | returns |
|---|---|---|---|
| depth(9) | 0 | 0 | 1 |
| depth(15) | 0 | 0 | 1 |
| depth(7) | 0 | 0 | 1 |
| depth(20) | 1 | 1 | 2 |
| depth(3) | 1 | 2 | **3** |

## Complexity

- **Time: O(n)** — every node is visited exactly once.
- **Space: O(h)** — recursion stack: O(log n) balanced, O(n) skewed (10^4 nodes is fine).

## Edge Cases

- Empty tree → 0.
- Single node → 1.
- Fully skewed tree (all left) → n.
- Clarify **nodes vs edges**: if the interviewer wants height in edges, return `depth - 1`
  (and decide what an empty tree returns, usually -1).

## Follow-ups & Interview Tips

- **Minimum depth** (LC 111) is *not* `1 + min(L, R)` — a node with one null child must use the
  other child. BFS that stops at the first leaf is cleaner.
- **Balanced Binary Tree** (LC 110) reuses this function with a `-1` sentinel for "unbalanced".
- **Iterative DFS**: stack of `(node, depth)` pairs.
- **N-ary tree depth** (LC 559): `1 + max over all children`.

## Related Problems

- [Minimum Depth of Binary Tree](https://leetcode.com/problems/minimum-depth-of-binary-tree/)
- [Balanced Binary Tree](https://leetcode.com/problems/balanced-binary-tree/)
- [Diameter of Binary Tree](https://leetcode.com/problems/diameter-of-binary-tree/)
- [Maximum Depth of N-ary Tree](https://leetcode.com/problems/maximum-depth-of-n-ary-tree/)
- [GFG – Height of Binary Tree](https://www.geeksforgeeks.org/problems/height-of-binary-tree/1)
