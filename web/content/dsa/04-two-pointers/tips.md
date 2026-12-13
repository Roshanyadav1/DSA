---
title: Two Pointers – Tips & Tricks
type: tips
---

## Tips & Tricks

1. **Sorted + pair → opposite ends.** If the sum is too small, `l++`. If it's too big, `r--`. Each move rules out a whole row of pairs.
2. **3Sum = sort + fix one + two-pointer.** Skip duplicates for both the fixed element and the pointers to avoid repeated triplets.
3. **Same-direction (read/write).** Remove duplicates: `w` marks where the next unique value goes, `r` scans.
4. **Container with most water.** Always move the **shorter** wall. Moving the taller one can never give a bigger area.
5. **Trapping rain water.** The water at i is `min(maxLeft, maxRight) - h[i]`. Two pointers move whichever side has the smaller max.
6. **When it fails.** Two pointers needs monotonic behaviour (usually a sorted array). If the input is unsorted and order matters, use hashing instead.

> 💡 See also: [General problem-solving tips](../../guides/TIPS_AND_TRICKS.md)
