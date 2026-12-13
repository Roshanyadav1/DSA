---
title: Trapping Rain Water
slug: trapping-rain-water
difficulty: Hard
order: 5
patterns: [two-pointers, prefix-max, stack]
companies: [Amazon, Google, Goldman Sachs, Meta, Microsoft]
leetcode: https://leetcode.com/problems/trapping-rain-water/
visualizer: trapping-rain-water
---

## Problem

Given `n` non-negative integers representing an elevation map where every bar has width 1, compute
how many units of water are trapped after it rains.

## Examples

```text
Input:  height = [0, 1, 0, 2, 1, 0, 1, 3, 2, 1, 2, 1]
Output: 6
```

```text
Input:  height = [4, 2, 0, 3, 2, 5]
Output: 9
Explanation: water above each bar = [0, 2, 4, 1, 2, 0] -> 9.
```

```text
Input:  height = [3, 2, 1]
Output: 0
Explanation: no right wall -> water runs off.
```

## Constraints

- `1 ≤ n ≤ 2 · 10⁴`
- `0 ≤ height[i] ≤ 10⁵`

## Intuition

Think **per bar**, not per container. The water above bar `i` is determined by the tallest wall on
its left and the tallest wall on its right:

```
 water[i] = min(maxLeft[i], maxRight[i]) - height[i]      (never negative)
```

```
 height = [0,1,0,2,1,0,1,3,2,1,2,1]

 3 |                      #
 2 |          #  ~  ~  ~  #  #  ~  #
 1 |    #  ~  #  #  ~  #  #  #  #  #  #
   +-------------------------------------
     0  1  2  3  4  5  6  7  8  9 10 11
   ~ = trapped water (1 + 1 + 2 + 1 + 1 = 6)
```

Precomputing `maxLeft` and `maxRight` arrays gives O(n) time / O(n) space. The **two-pointer**
insight removes the arrays: keep `leftMax` and `rightMax` while pointers converge. If
`leftMax < rightMax`, then for bar `l` the limiting side is the **left** — we know some bar on the
right is at least `rightMax > leftMax`, so `min(maxLeft, maxRight) = leftMax` exactly. Process `l`
and move it. Otherwise process `r` symmetrically.

## Approach 1: Brute Force

For every bar, scan left for its max and right for its max: O(n²) time, O(1) space.

**Better (prefix/suffix max):** build `maxLeft[i]` (left→right) and `maxRight[i]` (right→left),
then sum `min(...) − height[i]`. O(n) time, O(n) space. (A monotonic stack also gives O(n)/O(n)
by filling water layer by layer.)

## Approach 2: Optimal

1. `l = 0`, `r = n − 1`, `leftMax = rightMax = 0`, `water = 0`.
2. While `l < r`:
   - If `height[l] < height[r]`:
     - `leftMax = max(leftMax, height[l])`; `water += leftMax − height[l]`; `l++`.
   - Else:
     - `rightMax = max(rightMax, height[r])`; `water += rightMax − height[r]`; `r--`.
3. Return `water`.

Comparing `height[l] < height[r]` (current bars) is equivalent and standard: the side with the
shorter current bar is guaranteed to have a taller wall on the opposite side.

## Dry Run

`height = [4, 2, 0, 3, 2, 5]`

| Step | l | r | h[l] | h[r] | side | leftMax | rightMax | added | water |
|---|---|---|---|---|---|---|---|---|---|
| 1 | 0 | 5 | 4 | 5 | left | 4 | 0 | 0 | 0 |
| 2 | 1 | 5 | 2 | 5 | left | 4 | 0 | 2 | 2 |
| 3 | 2 | 5 | 0 | 5 | left | 4 | 0 | 4 | 6 |
| 4 | 3 | 5 | 3 | 5 | left | 4 | 0 | 1 | 7 |
| 5 | 4 | 5 | 2 | 5 | left | 4 | 0 | 2 | 9 |
| end | 5 | 5 | — | — | stop | — | — | — | **9** |

## Complexity

- **Time:** O(n) — each bar is processed exactly once.
- **Space:** O(1).

| Method | Time | Space |
|---|---|---|
| Brute force | O(n²) | O(1) |
| Prefix/suffix max arrays | O(n) | O(n) |
| Monotonic stack | O(n) | O(n) |
| Two pointers | O(n) | O(1) |

## Edge Cases

- `n < 3` → 0 (need two walls and a gap).
- Strictly increasing / decreasing → 0.
- Flat plateau → 0.
- Total water up to `2·10⁴ × 10⁵ = 2·10⁹` → exceeds `int`; use `long long` internally.

## Follow-ups & Interview Tips

- Present the **prefix/suffix max** solution first — it's the clearest — then optimise to two pointers.
- Be ready to justify why processing the smaller side is safe (see Intuition).
- **Trapping Rain Water II** (2D grid) → min-heap BFS from the border.
- Contrast with **Container With Most Water**: that picks one pair of walls; here every bar holds water.

## Related Problems

- [Container With Most Water](../03-container-with-most-water/)
- [Trapping Rain Water II](https://leetcode.com/problems/trapping-rain-water-ii/)
- [Largest Rectangle in Histogram](https://leetcode.com/problems/largest-rectangle-in-histogram/)
- [Trapping Rain Water (GFG)](https://www.geeksforgeeks.org/problems/trapping-rain-water-1587115621/1)
