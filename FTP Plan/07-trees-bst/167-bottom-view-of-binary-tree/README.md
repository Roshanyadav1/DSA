---
title: "Bottom view of binary tree"
number: 167
slug: 167-bottom-view-of-binary-tree
level: Intermediate
difficulty: Medium
patterns: [bfs, hashing]
link: https://www.geeksforgeeks.org/problems/bottom-view-of-binary-tree/1
---

## Problem

Return the nodes visible when the tree is viewed **from below**, from the leftmost column to the rightmost. The root has horizontal distance `hd = 0`. A left child has `hd - 1` and a right child has `hd + 1`. For each `hd`, the visible node is the **bottommost** one. If two nodes tie (same depth and same `hd`), take the one that comes **later** in level order.

- **Input:** the root of a binary tree.
- **Output:** a list of values ordered by `hd`.

## Example

```text
Input:  root = [20,8,22,5,3,null,25,null,null,10,14]

  hd:     -2  -1   0   1   2
                  20
                /    \
               8      22
              / \       \
             5   3       25
                / \
              10   14

hd -2: 5 | hd -1: 8, 10 -> 10 | hd 0: 20, 3 -> 3 | hd 1: 22, 14 -> 14 | hd 2: 25
Output: [5,10,3,14,25]
```

## Approach

This is the mirror idea of top view (#166). BFS visits nodes top to bottom, so the **last** node BFS sees in each column is the bottommost one. Just **overwrite** `map[hd]` on every visit. Ties at the same depth also resolve correctly: the later node in level order overwrites the earlier one.

1. BFS with `(node, hd)`, starting from `(root, 0)`.
2. On pop: `map[hd] = val`, always overwriting.
3. Push `(left, hd - 1)` and `(right, hd + 1)`.
4. Output the map values in key order.

## Dry Run

| Pop (node, hd) | map after |
|---|---|
| (20, 0) | {0:20} |
| (8, -1) | {-1:8, 0:20} |
| (22, 1) | {-1:8, 0:20, 1:22} |
| (5, -2) | {-2:5, ...} |
| (3, 0) | {..., 0:3, ...} |
| (25, 2) | {..., 2:25} |
| (10, -1) | {-2:5, -1:10, 0:3, 1:22, 2:25} |
| (14, 1) | {-2:5, -1:10, 0:3, 1:14, 2:25} |

## Complexity

- **Time:** O(n log n) with `std::map`, or O(n) with an `hd` offset array.
- **Space:** O(n) for the queue and the map.

## Edge Cases

- Empty tree gives `[]`.
- A single node gives `[root]`.
- Two nodes at the same depth and `hd` (for example, the right child of a left child and the left child of a right child): the later one in BFS wins.
- A skewed tree: every node is visible.

## Tips & Tricks

- Pair it with top view: **"top keeps the first, bottom keeps the last"**. The code differs by a single `if`.
- Use BFS. With DFS you must store `(depth, val)` and replace when `depth >= stored depth`. The `>=` matters for the tie rule.
- Not the same as "the leaves": an internal node can be at the bottom of its column, as `25`'s column shows.
- Common mistake: using `unordered_map` and forgetting to sort the keys at the end.

## Interview Follow-ups

- Top view (#166), left view, and right view (LC 199).
- Vertical order traversal (#164), which keeps every node per column.
- Do it in O(n) without a map: track `minHd` and `maxHd` first, then fill an array.
