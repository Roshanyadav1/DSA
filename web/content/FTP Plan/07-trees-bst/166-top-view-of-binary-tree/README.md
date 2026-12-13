---
title: "Top view of binary tree"
number: 166
slug: 166-top-view-of-binary-tree
level: Intermediate
difficulty: Medium
patterns: [bfs, hashing]
link: https://www.geeksforgeeks.org/problems/top-view-of-binary-tree/1
---

## Problem

Return the nodes visible when the tree is viewed **from above**, from the leftmost column to the rightmost. Give the root horizontal distance `hd = 0`. A left child has `hd - 1` and a right child has `hd + 1`. For each `hd`, the visible node is the **topmost** one. If two nodes are equally high, take the one that comes first in level order.

- **Input:** the root of a binary tree.
- **Output:** a list of values ordered by `hd`.

## Example

```text
Input:  root = [1,2,3,null,4,null,null,null,5,null,6]

  hd:   -1   0   1   2
             1
           /   \
          2     3
           \
            4            (hd 0, hidden under 1)
             \
              5          (hd 1, hidden under 3)
               \
                6        (hd 2, visible)

Output: [2,1,3,6]
```

## Approach

From above, the topmost node in each column hides everything under it. **BFS visits nodes top to bottom**, so the **first** node BFS meets for each `hd` is the visible one. Store it only if that `hd` hasn't been seen yet.

1. BFS with `(node, hd)` pairs, starting from `(root, 0)`.
2. On pop: if `hd` is not in `map`, set `map[hd] = val`.
3. Push `(left, hd - 1)` and `(right, hd + 1)`.
4. Output the map values in key order.

## Dry Run

| Pop (node, hd) | New hd? | map |
|---|---|---|
| (1, 0) | yes | {0:1} |
| (2, -1) | yes | {-1:2, 0:1} |
| (3, 1) | yes | {-1:2, 0:1, 1:3} |
| (4, 0) | no | unchanged |
| (5, 1) | no | unchanged |
| (6, 2) | yes | {-1:2, 0:1, 1:3, 2:6} |

## Complexity

- **Time:** O(n log n) with `std::map`. It becomes O(n) if you track `minHd` and `maxHd` and use an offset array or `unordered_map`.
- **Space:** O(n) for the queue and the map.

## Edge Cases

- Empty tree gives `[]`.
- A single node gives `[root]`.
- A deep left branch that drifts right (as in the example) is hidden. Only `hd` matters, not which side it hangs from.
- A skewed tree: every node is visible.

## Tips & Tricks

- **Top view = first per column (BFS). Bottom view (#167) = last per column (BFS).** Learn them as a pair.
- Use **BFS, not plain DFS**. DFS can reach a deep node in a column before a shallow one. If you use DFS, store `(level, val)` and keep the smallest level.
- `std::map` gives sorted columns for free. That is the easiest correct choice in an interview.
- Common mistake: printing only the left spine plus the right spine. That fails whenever an inner branch sticks out, as node `6` does here.

## Interview Follow-ups

- Bottom view (#167), left view, and right view (LC 199).
- Vertical order traversal (#164).
- Do it with DFS: store the topmost level per `hd`.
