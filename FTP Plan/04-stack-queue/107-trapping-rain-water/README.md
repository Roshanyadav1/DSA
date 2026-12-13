---
title: "Trapping rain water (stack method)"
number: 107
slug: 107-trapping-rain-water
level: Advanced
visualizer: trapping-rain-water
related: dsa/04-two-pointers/problems/05-trapping-rain-water
difficulty: Hard
patterns: [monotonic-stack, array]
link: https://leetcode.com/problems/trapping-rain-water/
---

> 📖 Full deep-dive with more approaches: [Trapping Rain Water](../../../dsa/04-two-pointers/problems/05-trapping-rain-water/)

## Problem

Given `n` non-negative bar heights (width 1 each), compute how many units of rain water are trapped
between the bars after raining. Solve it with a **stack**. The deep-dive covers the two-pointer and
prefix-max methods.

## Example

```text
Input:  [4, 2, 0, 3, 2, 5]                    Output: 9
Input:  [0, 1, 0, 2, 1, 0, 1, 3, 2, 1, 2, 1]  Output: 6
```

## Approach

The prefix-max method fills water **column by column**. The stack method fills it **layer by
layer (horizontally)**. Keep a decreasing stack of indices. When a taller bar `i` arrives, the bar
on top is a *floor* with a wall on each side: the new top on the left and `i` on the right. The
water above that floor, up to the lower wall, forms one rectangle.

Brute force: for each column, `min(maxLeft, maxRight) - h[i]` by scanning. That is O(n²).

1. For each `i`, while `h[i] > h[top]`:
   - `floor = h[top]`, pop.
   - If the stack is empty, break (no left wall, so the water spills).
   - `left = top`, `width = i - left - 1`, `water += width × (min(h[left], h[i]) - floor)`.
2. Push `i`.

## Dry Run

`h = [4, 2, 0, 3, 2, 5]`

| i | h[i] | pops (floor, left wall, width × depth) | stack after | water |
|---|---|---|---|---|
| 0 | 4 | – | [0] | 0 |
| 1 | 2 | – | [0, 1] | 0 |
| 2 | 0 | – | [0, 1, 2] | 0 |
| 3 | 3 | floor 0, left 1: 1 × (2-0) = 2; floor 2, left 0: 2 × (3-2) = 2 | [0, 3] | 4 |
| 4 | 2 | – | [0, 3, 4] | 4 |
| 5 | 5 | floor 2, left 3: 1 × 1 = 1; floor 3, left 0: 4 × 1 = 4; floor 4: no left wall | [5] | 9 |

## Complexity

- **Time:** O(n), since every index is pushed and popped once.
- **Space:** O(n) for the stack. (Two pointers get O(1). See the deep-dive.)

## Edge Cases

- Fewer than 3 bars → 0.
- Monotonic heights (only rising or only falling) → 0.
- Equal neighbouring heights: `h[i] > h[top]` (strict) avoids zero-depth layers. Equal floors produce depth 0 anyway.
- Popping the last element leaves no left wall, so you must break.

## Tips & Tricks

- "Water between bars" calls for one of three methods: prefix max (columns), stack (layers), or two pointers (O(1) space).
- The stack method matters when the interviewer explicitly asks for it, and its pattern is shared with #101.
- Depth = `min(leftWall, rightWall) - floor`, and width counts the bars strictly between the walls.
- Common bug: forgetting the empty-stack `break` after popping the floor.

## Interview Follow-ups

- Two-pointer O(1)-space solution (see the deep-dive).
- Trapping rain water II in a 2D grid (LeetCode 407): min-heap BFS from the border.
- Container with most water (LeetCode 11), a different problem that only uses two walls.
- Return the water per column instead of the total.
