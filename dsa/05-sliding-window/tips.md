---
title: Sliding Window – Tips & Tricks
type: tips
---

## Tips & Tricks

1. **Spot it.** Look for the words *contiguous*, *subarray/substring*, and *longest/shortest/max/min with a condition*.
2. **Fixed size k.** Add `a[r]`. Once `r >= k-1`, record the answer and remove `a[r-k+1]`.
3. **Variable size template.** Expand `r` every step. `while (window invalid) shrink l`. Update the answer when the window is valid.
4. **Longest vs shortest.** Longest: update the answer *after* shrinking. Shortest: update it *inside* the shrink loop.
5. **Track the window state.** Keep a count map or array and a `formed`/`distinct` counter so the validity check is O(1).
6. **Window max/min.** Use a monotonic deque of indices. Pop smaller values from the back and expired indices from the front.
7. **Negative numbers break it.** With negative numbers, shrinking doesn't reliably reduce the sum. Switch to prefix sum + hashmap.

> 💡 See also: [General problem-solving tips](../../guides/TIPS_AND_TRICKS.md)
