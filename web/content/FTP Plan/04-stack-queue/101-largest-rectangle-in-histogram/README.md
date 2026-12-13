---
title: "Largest rectangle in histogram"
number: 101
slug: 101-largest-rectangle-in-histogram
level: Intermediate
visualizer: largest-rectangle-histogram
difficulty: Hard
patterns: [monotonic-stack, array]
link: https://leetcode.com/problems/largest-rectangle-in-histogram/
---

## Problem

Given bar heights `h` of a histogram where every bar has width 1, return the area of the largest
rectangle that fits entirely inside the histogram.

## Example

```text
Input:  [2, 1, 5, 6, 2, 3]
Output: 10        (bars 5 and 6, height 5 × width 2)

Input:  [2, 4]
Output: 4
```

## Approach

The best rectangle has the height of *some* bar `i`, and it extends left and right until it hits a
bar **shorter** than `h[i]`. So `area(i) = h[i] × (nextSmaller(i) - prevSmaller(i) - 1)`.

A monotonic **increasing** stack finds both boundaries in one pass. When bar `i` is shorter than
the top, the top bar's right boundary is `i`, and its left boundary is the element below it in the
stack. Pop it and compute its area right away.

Brute force: for each bar expand left and right. That is O(n²).

1. Iterate `i = 0..n`, using height `0` at `i = n` as a sentinel to flush the stack.
2. While `h[top] >= cur`: pop `top`, `left = new top (or -1)`, `width = i - left - 1`, update the best area.
3. Push `i`.

## Dry Run

`h = [2, 1, 5, 6, 2, 3]`

| i | cur | popped (height × width) | stack after (indices) | best |
|---|---|---|---|---|
| 0 | 2 | – | [0] | 0 |
| 1 | 1 | idx0: 2 × 1 = 2 | [1] | 2 |
| 2 | 5 | – | [1, 2] | 2 |
| 3 | 6 | – | [1, 2, 3] | 2 |
| 4 | 2 | idx3: 6 × 1 = 6, idx2: 5 × 2 = 10 | [1, 4] | 10 |
| 5 | 3 | – | [1, 4, 5] | 10 |
| 6 | 0 | idx5: 3 × 1, idx4: 2 × 4 = 8, idx1: 1 × 6 = 6 | [6] | 10 |

## Complexity

- **Time:** O(n), since each index is pushed and popped once.
- **Space:** O(n) for the stack.

## Edge Cases

- Increasing heights: nothing pops until the sentinel.
- All bars equal → `h × n`.
- Zero-height bars split the histogram.
- Large values: `height × width` can exceed `int`, so use `long long`.

## Tips & Tricks

- "Largest rectangle / widest span where X is the minimum" means previous and next smaller, which calls for a monotonic stack.
- The sentinel 0 at the end avoids a separate cleanup loop.
- Width is `i - left - 1`, **not** `i - top`. The rectangle extends left past popped bars.
- Popping on `>=` (not just `>`) is fine. Equal bars get the correct area from the last one.
- This is the core of "maximal rectangle in a binary matrix".

## Interview Follow-ups

- Maximal rectangle of 1s in a binary matrix (LeetCode 85): run this per row on column heights.
- Maximum of minimum for every window size (#109) uses the same boundaries.
- Sum of subarray minimums (LeetCode 907).
- Divide-and-conquer or segment-tree solution, O(n log n).
