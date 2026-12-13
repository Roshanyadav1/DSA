---
title: Arrays – Tips & Tricks
type: tips
---

## Tips & Tricks

1. **Kadane in one line.** `cur = max(x, cur + x); best = max(best, cur);`. Restart the run when the running sum is a burden.
2. **Prefix sums for range queries.** Use `prefix[i+1] = prefix[i] + a[i]`, so `sum(l..r) = prefix[r+1] - prefix[l]`. The extra leading 0 removes the special cases.
3. **Rotate by k with three reverses.** reverse(all), reverse(first k), reverse(rest). Use `k %= n` first!
4. **In-place with a write pointer.** For move-zeroes or remove-element: keep `w`, and for every element to keep do `a[w++] = x`.
5. **Intervals: sort by start.** After sorting, an interval overlaps only with the last merged one.
6. **Track the min so far.** For buy/sell stock and similar problems, keep the best value seen so far as you scan.
7. **Watch out.** `v.size()` is unsigned. Write `i + 1 < v.size()`, never `i < v.size() - 1` (it wraps on an empty vector).

> 💡 See also: [General problem-solving tips](../../guides/TIPS_AND_TRICKS.md)
