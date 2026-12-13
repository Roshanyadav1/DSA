---
title: "Minimum swaps to sort array"
number: 28
slug: 028-minimum-swaps-to-sort-array
level: Advanced
difficulty: Medium
patterns: [cycle-decomposition, sorting]
link: https://www.geeksforgeeks.org/problems/minimum-swaps/1
---

## Problem

Given an array of **distinct** integers, return the minimum number of swaps (of any two
elements, not necessarily adjacent) needed to sort it in ascending order.

- Input: `vector<int> a` (distinct values)
- Output: minimum number of swaps

## Example

```text
Input:  a = [4, 3, 2, 1]
Output: 2          (swap 4<->1, swap 3<->2)

Input:  a = [1, 5, 4, 3, 2]
Output: 2          (swap 5<->2, swap 4<->3)
```

## Approach

**Intuition.** Compare the array with its sorted version. Each element must move to its target
position, and following "where does the element at position `i` belong?" forms **cycles**
(a permutation always decomposes into cycles). A cycle of length `L` needs exactly `L − 1` swaps:
each swap puts one element in its final place, and the last swap fixes two. Elements already in
place are cycles of length 1 and cost 0. So the answer is `Σ (L − 1)` over all cycles.

Brute force: selection-sort style, swapping the correct element into each position, is O(n²)
(still minimal, just slow without a position map).

1. Build `pos`: pairs `(value, originalIndex)`, sort by value. Now `pos[i].second` is the index
   where the element that belongs at `i` currently sits.
2. `visited[n] = false`. For each unvisited `i`, follow `j = pos[j].second` until returning to a
   visited index, counting the cycle length `L`.
3. Add `L − 1` to the answer.

## Dry Run

`a = [1, 5, 4, 3, 2]` → sorted pairs `(1,0) (2,4) (3,3) (4,2) (5,1)`, so `next = [0, 4, 3, 2, 1]`

| start i | cycle | L | swaps added | total |
|---------|-------|---|-------------|-------|
| 0 | 0 | 1 | 0 | 0 |
| 1 | 1 → 4 → 1 | 2 | 1 | 1 |
| 2 | 2 → 3 → 2 | 2 | 1 | 2 |
| 3, 4 | visited | - | - | 2 |

## Complexity

- **Time:** O(n log n) for sorting; the cycle walk is O(n) because each index is visited once.
- **Space:** O(n) for the pairs and the visited array.

## Edge Cases

- Already sorted → 0.
- Reverse sorted of length n → `n / 2` (all 2-cycles).
- Single element → 0.
- Duplicates break the "unique target" assumption; this version requires distinct values.

## Tips & Tricks

- Recognize it: "minimum swaps (any pair) to sort" → **cycle decomposition** of the permutation.
- Remember the formula: `answer = n − (number of cycles)`.
- If only **adjacent** swaps are allowed, the answer is instead the **inversion count** (#29).
- Common mistake: walking a cycle using values instead of target indices; work on indices.

## Interview Follow-ups

- Minimum adjacent swaps to sort → count inversions with merge sort.
- Minimum swaps to make two arrays identical (map one onto the other's positions).
- Minimum swaps to group all 1s together (sliding window).
- Minimum swaps to sort a binary tree level (LeetCode 2471, same cycle idea per level).
