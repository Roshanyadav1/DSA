---
title: "Trapping Rain Water problem"
number: 24
slug: 024-trapping-rain-water-problem
level: Intermediate
visualizer: trapping-rain-water
related: dsa/04-two-pointers/problems/05-trapping-rain-water
difficulty: Hard
patterns: [two-pointers, prefix-max]
link: https://leetcode.com/problems/trapping-rain-water/
---

> 📖 Full deep-dive with more approaches: [Trapping Rain Water](../../../dsa/04-two-pointers/problems/05-trapping-rain-water/)

## Problem

`height[i]` is the height of a bar of width 1. After it rains, how many units of water are trapped
between the bars? Input: `vector<int> height`. Output: total trapped water.

## Example

```text
Input:  height = [0, 1, 0, 2, 1, 0, 1, 3, 2, 1, 2, 1]
Output: 6

Input:  height = [4, 2, 0, 3, 2, 5]
Output: 9
```

## Approach

**Intuition.** Water above bar `i` is `min(maxLeft[i], maxRight[i]) − height[i]`. With two
pointers, whichever side has the smaller current wall is the limiting side: if
`height[l] < height[r]`, a wall at least `height[r]` exists on the right, so bar `l`'s level is
decided by `leftMax` alone.

Brute force: scan left and right for every bar, O(n²). Prefix/suffix max arrays give O(n) time,
O(n) space.

1. `l = 0`, `r = n − 1`, `leftMax = rightMax = 0`, `water = 0`.
2. While `l < r`: if `height[l] < height[r]`, update `leftMax`, add `leftMax − height[l]`, `l++`.
   Otherwise do the same on the right and `r--`.

## Dry Run

`height = [4, 2, 0, 3, 2, 5]`

| l | r | side | leftMax | rightMax | added | water |
|---|---|------|---------|----------|-------|-------|
| 0 | 5 | L (4<5) | 4 | 0 | 0 | 0 |
| 1 | 5 | L | 4 | 0 | 2 | 2 |
| 2 | 5 | L | 4 | 0 | 4 | 6 |
| 3 | 5 | L | 4 | 0 | 1 | 7 |
| 4 | 5 | L | 4 | 0 | 2 | 9 |

## Complexity

- **Time:** O(n). The pointers together cross the array once.
- **Space:** O(1). Four integers.

## Edge Cases

- Fewer than 3 bars → 0.
- Strictly increasing or decreasing heights → 0.
- All bars equal → 0.
- Large inputs: accumulate in `long long`.

## Tips & Tricks

- Recognize it: "water between bars" → per-bar `min(leftMax, rightMax) − h`.
- Remember: **move the shorter side**, its water level is already known.
- Don't confuse with Container With Most Water (that picks two lines, ignores bars in between).
- Common mistake: subtracting before updating the max, which produces negative water.

## Interview Follow-ups

- Solve with a monotonic stack (fills water layer by layer).
- Trapping Rain Water II on a 2D grid (min-heap BFS from the border).
- Return the water above each bar instead of the total.
