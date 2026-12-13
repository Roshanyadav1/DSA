---
title: Sorting – Tips & Tricks
type: tips
---

## Tips & Tricks

1. **In interviews, use `std::sort`.** Write your own sort only if asked. Know the trade-offs: merge is stable, quick is in-place, heap is O(1) space.
2. **Custom comparators.** A comparator must be a *strict* ordering: use `<`, never `<=`, or `sort` can crash.
3. **Sorting unlocks other patterns.** Two pointers, greedy on intervals, binary search and duplicate skipping all usually start with a sort.
4. **Counting sort.** When values are small (e.g. 0–100 or colors 0/1/2), count them in O(n + k).
5. **Dutch National Flag.** Three pointers `low, mid, high` sort 0/1/2 in one pass.
6. **Quick sort worst case.** Already-sorted input with the last element as pivot gives O(n²). Pick a random pivot.
7. **Stability matters.** Use `stable_sort` when sorting by multiple keys one after another.

> 💡 See also: [General problem-solving tips](../../guides/TIPS_AND_TRICKS.md)
