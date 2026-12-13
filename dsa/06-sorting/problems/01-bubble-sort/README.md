---
title: Bubble Sort
slug: bubble-sort
difficulty: Easy
order: 1
patterns: [sorting, array, brute-force]
companies: [TCS, Infosys, Wipro, Amazon]
leetcode: https://www.geeksforgeeks.org/problems/bubble-sort/1
visualizer: bubble-sort
---

## Problem

Sort an array of integers in ascending order **in place** using bubble sort: repeatedly step
through the array, compare adjacent elements, and swap them if they are in the wrong order.

## Examples

```text
Input:  arr = [5, 1, 4, 2, 8]
Output: [1, 2, 4, 5, 8]
Explanation: after pass 1 the largest (8) is at the end; after pass 2, 5 is in place; etc.
```

```text
Input:  arr = [1, 2, 3, 4, 5]
Output: [1, 2, 3, 4, 5]
Explanation: the first pass makes no swaps, so the optimized version stops after one pass (O(n)).
```

```text
Input:  arr = [3, -1, 3, 0]
Output: [-1, 0, 3, 3]
```

## Constraints

- `1 <= arr.length <= 10^3` (bubble sort is O(n²); it's a teaching algorithm)
- `-10^5 <= arr[i] <= 10^5`

## Intuition

Think of bubbles rising in water: big elements "bubble up" to the end. In one left-to-right pass,
every time we see a bigger element we carry it along by swapping, so the **largest element of the
unsorted part ends up at its final position** at the end of the pass.

```text
Pass 1 on [5 1 4 2 8]:
  (5 1) 4 2 8   → swap → 1 5 4 2 8
  1 (5 4) 2 8   → swap → 1 4 5 2 8
  1 4 (5 2) 8   → swap → 1 4 2 5 8
  1 4 2 (5 8)   → ok   → 1 4 2 5 8     8 is now fixed  ✓
```

After pass `i`, the last `i` elements are sorted, so each pass can stop one position earlier.

## Approach 1: Brute Force

The naïve bubble sort: always run `n−1` full passes over the array, even if it's already sorted.

- Time: **O(n²)** in every case (≈ n²/2 comparisons).
- Space: **O(1)**.

## Approach 2: Optimal

Optimized bubble sort (still O(n²) worst case — "optimal" among bubble sort variants):

1. For `pass = 0 .. n−2`:
   1. `swapped = false`.
   2. For `j = 0 .. n−2−pass` (skip the already sorted tail):
      - if `arr[j] > arr[j+1]` → swap them, `swapped = true`.
   3. If `!swapped` → the array is sorted; **break early**.

Using `>` (not `>=`) means equal elements are never swapped → the sort is **stable**.

## Dry Run

`arr = [5, 1, 4, 2, 8]`

| pass | comparisons → array after pass | swaps | swapped? | sorted tail |
|---|---|---|---|---|
| 0 | (5,1)s (5,4)s (5,2)s (5,8) → [1,4,2,5,8] | 3 | yes | [8] |
| 1 | (1,4) (4,2)s (4,5) → [1,2,4,5,8] | 1 | yes | [5,8] |
| 2 | (1,2) (2,4) → [1,2,4,5,8] | 0 | **no → stop** | – |

Output: **[1, 2, 4, 5, 8]** after 3 passes instead of 4.

## Complexity

- **Time:** worst/average **O(n²)** (reverse-sorted input does n(n−1)/2 swaps); best **O(n)** on
  already-sorted input thanks to the `swapped` flag.
- **Space: O(1)** — in place.
- **Stable: yes.**

## Edge Cases

- Single element or empty array → nothing to do.
- Already sorted → one pass, zero swaps.
- Reverse sorted → maximum swaps.
- Duplicates → stay in original relative order (stable).

## Follow-ups & Interview Tips

- *Number of swaps = number of inversions* in the array — a nice fact to mention.
- *Why does anyone use it?* Educational; detects "already sorted" cheaply; trivial to implement.
  Insertion sort is almost always better in practice.
- *Cocktail shaker sort* goes left→right then right→left to move small elements faster.
- Recursive bubble sort: one pass, then recurse on `n−1`.

## Related Problems

- [Insertion Sort](../02-insertion-sort/)
- [Selection Sort (GFG)](https://www.geeksforgeeks.org/problems/selection-sort/1)
- [Sort an Array](https://leetcode.com/problems/sort-an-array/)
- [Count Inversions (GFG)](https://www.geeksforgeeks.org/problems/inversion-of-array-1587115620/1)
