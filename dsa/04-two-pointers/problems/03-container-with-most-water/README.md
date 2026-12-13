---
title: Container With Most Water
slug: container-with-most-water
difficulty: Medium
order: 3
patterns: [two-pointers, greedy, array]
companies: [Amazon, Google, Meta, Bloomberg, Microsoft]
leetcode: https://leetcode.com/problems/container-with-most-water/
---

## Problem

You are given `n` vertical lines; line `i` goes from `(i, 0)` to `(i, height[i])`. Pick two lines
that, together with the x-axis, form a container holding the most water. Return that maximum
amount. The container can't be tilted.

Water held by lines `i < j` = `min(height[i], height[j]) × (j − i)`.

## Examples

```text
Input:  height = [1, 8, 6, 2, 5, 4, 8, 3, 7]
Output: 49
Explanation: lines at index 1 (h=8) and 8 (h=7): min(8,7) * (8-1) = 7 * 7 = 49.
```

```text
Input:  height = [1, 1]
Output: 1
```

```text
Input:  height = [4, 3, 2, 1, 4]
Output: 16
Explanation: the two 4s at indices 0 and 4: 4 * 4 = 16.
```

## Constraints

- `2 ≤ n ≤ 10⁵`
- `0 ≤ height[i] ≤ 10⁴`

## Intuition

```
 8 |    #                   #
 7 |    #                   #       #
 6 |    #   #               #       #
 5 |    #   #       #       #       #
 4 |    #   #       #   #   #       #
 3 |    #   #       #   #   #   #   #
 2 |    #   #   #   #   #   #   #   #
 1 |#   #   #   #   #   #   #   #   #
   +-----------------------------------
    0   1   2   3   4   5   6   7   8
        ^---- width 7, height 7 ----^   area 49
```

Start with the **widest** container (`l = 0`, `r = n − 1`). Every move inward reduces the width by
1, so the only hope of a bigger area is a **taller limiting wall**.

The area is limited by the **shorter** wall. If we moved the taller wall, the new `min` can be at
most the shorter wall's height again while width drops → area can only get worse. So **move the
shorter wall** — it's the only move that could help. Every pair we skip is provably not better.

## Approach 1: Brute Force

Try all pairs `i < j`, compute area, track max. O(n²) → 5·10⁹ for `n = 10⁵`, too slow.

## Approach 2: Optimal

1. `l = 0`, `r = n − 1`, `best = 0`.
2. While `l < r`:
   1. `best = max(best, min(h[l], h[r]) × (r − l))`.
   2. If `h[l] < h[r]` → `l++`; else → `r--`.
3. Return `best`.

(When the heights are equal, moving either is fine — neither can be part of a bigger container
with the other wall still in place.)

## Dry Run

`height = [1, 8, 6, 2, 5, 4, 8, 3, 7]`

| Step | l | r | h[l] | h[r] | width | area | best | move |
|---|---|---|---|---|---|---|---|---|
| 1 | 0 | 8 | 1 | 7 | 8 | 8 | 8 | l++ (1 < 7) |
| 2 | 1 | 8 | 8 | 7 | 7 | 49 | **49** | r-- |
| 3 | 1 | 7 | 8 | 3 | 6 | 18 | 49 | r-- |
| 4 | 1 | 6 | 8 | 8 | 5 | 40 | 49 | r-- (equal) |
| 5 | 1 | 5 | 8 | 4 | 4 | 16 | 49 | r-- |
| 6 | 1 | 4 | 8 | 5 | 3 | 15 | 49 | r-- |
| 7 | 1 | 3 | 8 | 2 | 2 | 4 | 49 | r-- |
| 8 | 1 | 2 | 8 | 6 | 1 | 6 | 49 | r-- |
| end | 1 | 1 | — | — | — | — | **49** | stop |

## Complexity

- **Time:** O(n) — each iteration moves one pointer; `n − 1` iterations.
- **Space:** O(1).

## Edge Cases

- Two lines → single container.
- Zero heights → area 0.
- All equal heights → widest pair wins.
- Area up to `10⁴ × 10⁵ = 10⁹` fits in `int` but is close — `long long` is safer for larger limits.

## Follow-ups & Interview Tips

- The interviewer *will* ask why moving the shorter line is safe — rehearse the "min can't increase,
  width decreases" argument.
- Optional micro-optimisation: after moving, skip lines not taller than the wall you just left.
- Don't confuse with **Trapping Rain Water** (sum of water over every bar, not one container).

## Related Problems

- [Trapping Rain Water](../05-trapping-rain-water/)
- [Largest Rectangle in Histogram](https://leetcode.com/problems/largest-rectangle-in-histogram/)
- [Two Sum II](../02-two-sum-ii-sorted/)
- [Container With Most Water (GFG)](https://www.geeksforgeeks.org/problems/container-with-most-water0535/1)
