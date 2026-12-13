---
title: Binary Tree Level Order Traversal
slug: level-order-traversal
difficulty: Medium
order: 5
patterns: [tree, bfs, queue]
companies: [Amazon, Meta, Microsoft, LinkedIn, Bloomberg]
leetcode: https://leetcode.com/problems/binary-tree-level-order-traversal/
visualizer: tree-level-order
---

## Problem

Given the `root` of a binary tree, return its node values **level by level**, from left to right
within each level. The output is a list of lists — one inner list per level.

## Examples

```text
Input:  root = [3,9,20,null,null,15,7]

            3          <- level 0
           / \
          9   20       <- level 1
             /  \
            15   7     <- level 2

Output: [[3],[9,20],[15,7]]
```

```text
Input:  root = [1]
Output: [[1]]
```

```text
Input:  root = []
Output: []
```

## Constraints

- Number of nodes in `[0, 2000]`
- `-1000 <= Node.val <= 1000`

## Intuition

"Level by level" = **breadth-first**: finish everything at distance `d` from the root before
touching distance `d+1`. A **queue** (FIFO) gives exactly that order — children are added to the
back, so they wait until the whole current level has been served.

The extra trick to *group* nodes by level: at the start of each round, the queue contains
**exactly** one full level. Record `sz = q.size()` and pop exactly `sz` nodes.

```text
queue: [3]          -> sz=1, pop 3, push 9,20       level [3]
queue: [9,20]       -> sz=2, pop 9, pop 20 (push 15,7)  level [9,20]
queue: [15,7]       -> sz=2, pop both               level [15,7]
queue: []           -> done
```

## Approach 1: Brute Force

Compute the height `h`, then for each level `d = 0..h-1` run a DFS that collects nodes at depth
`d` (`printLevel(root, d)`).

- Each DFS is O(n) → **Time O(n · h)**, which is O(n^2) on a skewed tree. Space O(h).

(A better DFS alternative: preorder passing `depth`, appending to `res[depth]` — O(n). It is a
nice talking point but BFS is the canonical answer.)

## Approach 2: Optimal

1. If `root` is null, return `[]`.
2. Push `root` into a queue.
3. While the queue is not empty:
   1. `sz = q.size()` — the number of nodes on the current level.
   2. Repeat `sz` times: pop the front, append its value to `level`, push its non-null
      left then right child.
   3. Append `level` to the result.
4. Return the result.

## Dry Run

Example 1:

| round | sz | popped (in order) | pushed | queue after | level added |
|---|---|---|---|---|---|
| 1 | 1 | 3 | 9, 20 | [9, 20] | [3] |
| 2 | 2 | 9, 20 | 15, 7 (from 20) | [15, 7] | [9, 20] |
| 3 | 2 | 15, 7 | — | [] | [15, 7] |

Result: `[[3],[9,20],[15,7]]`.

## Complexity

- **Time: O(n)** — each node enters and leaves the queue once.
- **Space: O(w)** — w = maximum width of the tree; up to ~n/2 for the last level of a perfect tree,
  so O(n) worst case. The output itself is O(n).

## Edge Cases

- Empty tree → `[]` (don't push a null root!).
- Single node → `[[val]]`.
- Skewed tree → each level has one node; queue size stays 1.
- Missing children in the middle — just skip null children, never push `nullptr`.

## Follow-ups & Interview Tips

- **Bottom-up** level order (LC 107): reverse the result at the end.
- **Zigzag** (LC 103): reverse every odd level (or fill `level` from the back).
- **Right side view** (LC 199): take the last element of each level.
- **Average of levels** (LC 637), **largest value per row** (LC 515): aggregate per round.
- **Minimum depth** (LC 111): BFS stops at the first leaf → faster than DFS on unbalanced trees.
- Mention why `sz` must be captured *before* the inner loop: the queue grows while you push children.

## Related Problems

- [Binary Tree Level Order Traversal II](https://leetcode.com/problems/binary-tree-level-order-traversal-ii/)
- [Binary Tree Zigzag Level Order Traversal](https://leetcode.com/problems/binary-tree-zigzag-level-order-traversal/)
- [Binary Tree Right Side View](https://leetcode.com/problems/binary-tree-right-side-view/)
- [Average of Levels in Binary Tree](https://leetcode.com/problems/average-of-levels-in-binary-tree/)
- [Minimum Depth of Binary Tree](https://leetcode.com/problems/minimum-depth-of-binary-tree/)
- [GFG – Level Order Traversal](https://www.geeksforgeeks.org/problems/level-order-traversal/1)
