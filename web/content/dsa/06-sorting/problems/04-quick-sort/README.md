---
title: Quick Sort
slug: quick-sort
difficulty: Medium
order: 4
patterns: [sorting, divide-and-conquer, partition, recursion]
companies: [Amazon, Microsoft, Google, Adobe, Samsung]
leetcode: https://www.geeksforgeeks.org/problems/quick-sort/1
visualizer: quick-sort
---

## Problem

Sort an array of integers in ascending order **in place** using quick sort: choose a pivot,
partition the array so smaller elements come before it and larger ones after it, then recursively
sort the two parts.

## Examples

```text
Input:  arr = [10, 80, 30, 90, 40, 50, 70]
Output: [10, 30, 40, 50, 70, 80, 90]
```

```text
Input:  arr = [4, 1, 3, 9, 7]
Output: [1, 3, 4, 7, 9]
```

```text
Input:  arr = [2, 2, 2, 1]
Output: [1, 2, 2, 2]
```

## Constraints

- `1 <= arr.length <= 10^5`
- `-10^9 <= arr[i] <= 10^9`

## Intuition

Merge sort does the hard work **after** the recursive calls (merging). Quick sort does it
**before**: partitioning puts the pivot at its **final sorted position**, with everything smaller
on its left and everything larger on its right. Then the two sides are independent subproblems and
nothing needs to be merged.

```text
[10 80 30 90 40 50 70]   pivot = 70 (last element)
 partition →
[10 30 40 50] 70 [90 80]
 < 70         ^final   > 70
 recurse      place    recurse
```

**Lomuto partition** (used below): `i` marks the end of the "< pivot" zone. Scan `j` from `lo` to
`hi−1`; whenever `arr[j] < pivot`, swap it into the zone and grow the zone. Finally swap the pivot
right after the zone.

```text
 lo           i        j          hi
 [ < pivot  | >= pivot | unknown | P ]
```

**Pivot choice matters.** Always picking the last element on already-sorted input gives partitions
of size n−1 and 0 → O(n²). Picking a **random** pivot (swap it to the end first) makes that
astronomically unlikely.

## Approach 1: Brute Force

Any O(n²) sort (bubble, insertion, selection), or quick sort with a fixed last-element pivot, which
degrades to O(n²) on sorted or reverse-sorted input.

- Time: **O(n²)** worst case.
- Space: **O(1)** (O(n) recursion depth for the bad quick sort).

## Approach 2: Optimal

Randomized quick sort with Lomuto partition:

1. `quickSort(lo, hi)`: if `lo >= hi` return.
2. Pick random index `r` in `[lo, hi]`, swap `arr[r]` with `arr[hi]` (pivot now at the end).
3. **Partition:** `pivot = arr[hi]`, `i = lo`. For `j = lo .. hi−1`: if `arr[j] < pivot`, swap
   `arr[i]`, `arr[j]`, `i++`. Finally swap `arr[i]`, `arr[hi]`. Pivot is at index `p = i`.
4. Recurse on `[lo, p−1]` and `[p+1, hi]`.

(To guarantee O(log n) stack: recurse into the smaller side, loop on the larger side.
For many duplicates, use 3-way partitioning — see [Sort Colors](../05-sort-colors/).)

## Dry Run

`arr = [10, 80, 30, 90, 40, 50, 70]`, first partition with pivot = 70 (for illustration, no random swap).

| j | arr[j] | arr[j] < 70? | action | array | i after |
|---|---|---|---|---|---|
| 0 | 10 | yes | swap a[0],a[0] | [10,80,30,90,40,50,70] | 1 |
| 1 | 80 | no | – | [10,80,30,90,40,50,70] | 1 |
| 2 | 30 | yes | swap a[1],a[2] | [10,30,80,90,40,50,70] | 2 |
| 3 | 90 | no | – | [10,30,80,90,40,50,70] | 2 |
| 4 | 40 | yes | swap a[2],a[4] | [10,30,40,90,80,50,70] | 3 |
| 5 | 50 | yes | swap a[3],a[5] | [10,30,40,50,80,90,70] | 4 |
| end | – | – | swap a[4],a[6] (pivot) | [10,30,40,50,**70**,90,80] | p = 4 |

Then recurse on `[10,30,40,50]` and `[90,80]` → final **[10,30,40,50,70,80,90]**.

## Complexity

- **Time:** average **O(n log n)** (random pivot splits the array reasonably on average);
  worst **O(n²)** (consistently terrible pivots — extremely unlikely with randomization); best O(n log n).
- **Space: O(log n)** average recursion stack (O(n) worst; O(log n) guaranteed if you recurse on the
  smaller side first).
- **Stable: no. In-place: yes.**

## Edge Cases

- Already sorted / reverse sorted input → why we randomize the pivot.
- All equal elements → Lomuto makes every partition maximally unbalanced (O(n²)); 3-way partition fixes it.
- Two elements; single element.
- Very large values: comparisons only, no arithmetic → no overflow.

## Follow-ups & Interview Tips

- **Quickselect** ([Kth Largest Element](https://leetcode.com/problems/kth-largest-element-in-an-array/)):
  partition once, recurse into only the side that contains index k → average O(n).
- **Hoare partition** does fewer swaps (two pointers from both ends) — mention it as an alternative.
- Be ready to explain *why quick sort is often faster than merge sort in practice*: in-place,
  sequential memory access, small constant factors.
- `std::sort` = introsort (quick sort + heap sort fallback + insertion sort for small ranges).

## Related Problems

- [Kth Largest Element in an Array](https://leetcode.com/problems/kth-largest-element-in-an-array/)
- [Sort an Array](https://leetcode.com/problems/sort-an-array/)
- [Sort Colors](../05-sort-colors/)
- [Merge Sort](../03-merge-sort/)
- [Wiggle Sort II](https://leetcode.com/problems/wiggle-sort-ii/)
