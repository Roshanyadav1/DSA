---
title: "Vertical order traversal"
number: 164
slug: 164-vertical-order-traversal
level: Intermediate
difficulty: Hard
patterns: [bfs, hashing, sorting]
link: https://leetcode.com/problems/vertical-order-traversal-of-a-binary-tree/
---

## Problem

Give the root position `(row 0, col 0)`. A left child sits at `(row + 1, col - 1)` and a right child at `(row + 1, col + 1)`. Return the nodes **column by column from left to right**. Within a column, order them top to bottom, and break ties (same row **and** same column) by **smaller value first**.

- **Input:** the root of a binary tree.
- **Output:** a list of columns, each a list of values.

## Example

```text
Input:  root = [1,2,3,4,5,6,7]

  col:   -2  -1   0   1   2
                  1                row 0
              2       3            row 1
            4   5   6   7          row 2
                (5 and 6 both at row 2, col 0)

Output: [[4],[2],[1,5,6],[3],[7]]
```

## Approach

Every node gets a coordinate. Collect `(col, row, val)` for all nodes, then **sort**. The sort order matches the required output exactly: by column, then by row, then by value. A `map<int, vector<pair<int,int>>>` keyed by column keeps the columns ordered for free.

1. BFS (or DFS) from `(root, 0, 0)`. For each node, add `(row, val)` to `cols[col]`.
2. Push the left child with `(row + 1, col - 1)` and the right child with `(row + 1, col + 1)`.
3. For each column in increasing order, sort its `(row, val)` pairs and output the values.

## Dry Run

| Node | row | col | cols after |
|---|---|---|---|
| 1 | 0 | 0 | {0:[(0,1)]} |
| 2 | 1 | -1 | {-1:[(1,2)], 0:[(0,1)]} |
| 3 | 1 | 1 | ... 1:[(1,3)] |
| 4 | 2 | -2 | -2:[(2,4)] |
| 5 | 2 | 0 | 0:[(0,1),(2,5)] |
| 6 | 2 | 0 | 0:[(0,1),(2,5),(2,6)] |
| 7 | 2 | 2 | 2:[(2,7)] |

Sorted output: `[[4],[2],[1,5,6],[3],[7]]`.

## Complexity

- **Time:** O(n log n). The column map inserts and the per-column sorts dominate.
- **Space:** O(n) for the stored coordinates.

## Edge Cases

- Empty tree gives `[]`.
- Duplicate values in the same cell are both kept, in sorted order.
- A skewed tree gives one node per column.
- Columns can be negative. Use a `map`, or offset by the minimum column.

## Tips & Tricks

- Recognize the family: **vertical order, top view (#166), bottom view (#167)** all assign a horizontal distance (`col`) to every node.
- The LeetCode version sorts ties by value. The GFG version keeps **level-order** order for ties. Ask which tie-break applies.
- For the GFG variant, skip the sort: BFS already gives top-to-bottom order, and nodes in the same cell come out left to right.
- Common mistake: using DFS without storing the row. DFS visits deeper nodes before shallower ones, so the row is needed for sorting.

## Interview Follow-ups

- LC 314 (premium): the same idea with BFS order for ties.
- Vertical sum of each column.
- Avoid the map: track `minCol` and `maxCol` and use a vector of size `maxCol - minCol + 1`.
