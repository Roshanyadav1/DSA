---
title: "Maximum path sum in binary tree"
number: 168
slug: 168-maximum-path-sum-in-binary-tree
level: Intermediate
difficulty: Hard
patterns: [dfs, bottom-up, global-answer]
link: https://leetcode.com/problems/binary-tree-maximum-path-sum/
---

## Problem

A **path** is any sequence of nodes connected by edges, with each node used at most once. It does not need to pass through the root or end at a leaf, and it has at least one node. Return the **maximum sum** of node values over all paths. Values can be negative.

- **Input:** the root of a non-empty binary tree.
- **Output:** an integer, the maximum path sum.

## Example

```text
Input:  root = [-10,9,20,null,null,15,7]

           -10
           /  \
          9    20
              /  \
             15   7

Output: 42   (15 -> 20 -> 7)

Input:  root = [1,2,3]   ->  6   (2 -> 1 -> 3)
```

## Approach

This is the diameter pattern (#159) with weights. Every path has a **highest node** where it bends. A path bending at `x` has sum `x->val + gainLeft + gainRight`, where a **gain** is the best downward path sum starting at that child. A **negative gain is useless**, because you would rather not extend into that subtree at all, so clamp it with `max(0, ...)`.

The recursion returns the best **one-armed** path to the parent (a parent can extend only one side), and it records the **two-armed** path in a global answer.

- **Brute force:** try every node as the bend point and recompute gains each time. That is O(n²).

1. `gain(null) = 0`.
2. `L = max(0, gain(left))`, `R = max(0, gain(right))`.
3. `best = max(best, val + L + R)`, the path bending here.
4. Return `val + max(L, R)` to the parent.

## Dry Run

| Node | L | R | val + L + R | best | returns |
|---|---|---|---|---|---|
| 9 | 0 | 0 | 9 | 9 | 9 |
| 15 | 0 | 0 | 15 | 15 | 15 |
| 7 | 0 | 0 | 7 | 15 | 7 |
| 20 | 15 | 7 | 42 | **42** | 35 |
| -10 | 9 | 35 | 34 | 42 | 25 |

## Complexity

- **Time:** O(n). A single postorder pass.
- **Space:** O(h) recursion stack.

## Edge Cases

- All values negative, for example `[-3]` or `[-2,-1]`: the answer is the single largest value. That is why `best` starts at `INT_MIN`, **not** 0.
- A single node gives its value.
- Large sums: use `long long` if values times n could overflow `int`. LeetCode bounds fit in `int`.

## Tips & Tricks

- Pattern: **"return one arm, record both arms"**. The same skeleton as diameter, with `max(0, ...)` to drop negative branches.
- Clamp the **children's gains**, not the node's own value. A node must always include itself.
- Common mistakes: starting `best = 0`, which breaks on all-negative trees, and returning `val + L + R` upward.
- Recognize it: "any path", "need not pass through root", "maximum sum".

## Interview Follow-ups

- Return the actual path, not only the sum.
- Maximum sum of a root-to-leaf path, or a leaf-to-leaf path (GFG). The leaf-to-leaf version needs both children to exist.
- Longest univalue path (LC 687), the same skeleton.
- Path Sum III (LC 437): count downward paths with a given sum using prefix sums.
