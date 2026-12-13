---
title: Binary Search – Tips & Tricks
type: tips
---

## Tips & Tricks

1. **Overflow-safe mid.** `mid = lo + (hi - lo) / 2`.
2. **Decide your loop invariant.** `while (lo <= hi)` to find an exact match. `while (lo < hi)` with `hi = mid` to find the first true.
3. **First/last occurrence.** On a match, record it and keep searching left (for first) or right (for last).
4. **Binary search on the answer.** If "can we do it with X?" is monotonic (false…false true…true), binary search X. Examples: Koko bananas, ship capacity, split array.
5. **Rotated array.** At least one half is always sorted. Check whether the target lies inside the sorted half.
6. **STL.** `lower_bound` gives the first element ≥ x, `upper_bound` the first > x. The count of x is their difference.
7. **Debug tip.** If it loops forever, check whether `lo = mid` could repeat. Use `mid = lo + (hi - lo + 1) / 2` in that case.

> 💡 See also: [General problem-solving tips](../../guides/TIPS_AND_TRICKS.md)
