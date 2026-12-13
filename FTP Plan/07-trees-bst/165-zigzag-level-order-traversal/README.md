---
title: "Zigzag level order traversal"
number: 165
slug: 165-zigzag-level-order-traversal
level: Intermediate
difficulty: Medium
patterns: [bfs, queue]
link: https://leetcode.com/problems/binary-tree-zigzag-level-order-traversal/
---

## Problem

Return the level order traversal of a binary tree, but **alternate the direction**: level 0 left to right, level 1 right to left, level 2 left to right, and so on.

- **Input:** the root of a binary tree.
- **Output:** a list of levels, each read in its zigzag direction.

## Example

```text
Input:  root = [3,9,20,null,null,15,7]

            3          ->  left to right : [3]
           / \
          9   20       <-  right to left : [20,9]
             /  \
            15   7     ->  left to right : [15,7]

Output: [[3],[20,9],[15,7]]
```

## Approach

The BFS **order of visiting** stays exactly as in normal level order (#151). Only the **position where each value is written** changes. Pre-size the level vector to `sz`. When going left to right, write the i-th popped node to index `i`. When going right to left, write it to index `sz - 1 - i`. That avoids reversing, and it avoids fiddling with child-push order.

1. Run a normal BFS with `leftToRight = true`.
2. For each level, create `vector<int> level(sz)`. For the i-th popped node, set `idx = leftToRight ? i : sz - 1 - i` and `level[idx] = val`.
3. Push the children as usual. After the level, flip `leftToRight`.

## Dry Run

| Level | Queue | sz | dir | writes | level |
|---|---|---|---|---|---|
| 0 | [3] | 1 | left to right | 3 to 0 | [3] |
| 1 | [9,20] | 2 | right to left | 9 to 1, 20 to 0 | [20,9] |
| 2 | [15,7] | 2 | left to right | 15 to 0, 7 to 1 | [15,7] |

## Complexity

- **Time:** O(n). Each node is processed once.
- **Space:** O(w) for the queue (plus the output).

## Edge Cases

- Empty tree gives `[]`.
- A single node gives `[[v]]`.
- Levels of size 1 look the same in both directions.

## Tips & Tricks

- Recognize it: "spiral order", "zigzag", "alternate directions" all mean level order plus a direction flag.
- The index trick (`sz - 1 - i`) is cleaner than `reverse()` and keeps the BFS untouched.
- Alternative: a **deque** (pop front and push back, then pop back and push front), or **two stacks**. These are classic answers on GFG.
- Common mistake: changing the order in which children are pushed. That corrupts the next level.

## Interview Follow-ups

- Spiral order using two stacks, with no index trick.
- Print a matrix in spiral order (a similar name but a different problem).
- Zigzag starting right to left: just initialize the flag to `false`.
