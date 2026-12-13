---
title: Merge Sort
slug: merge-sort
difficulty: Medium
order: 3
patterns: [sorting, divide-and-conquer, recursion]
companies: [Amazon, Microsoft, Google, Goldman Sachs, Flipkart]
leetcode: https://leetcode.com/problems/sort-an-array/
visualizer: merge-sort
---

## Problem

Sort an array of integers in ascending order in **O(n log n)** time using merge sort
(LeetCode 912 "Sort an Array" forbids built-in sort functions — a good place to practise).

## Examples

```text
Input:  nums = [38, 27, 43, 3, 9, 82, 10]
Output: [3, 9, 10, 27, 38, 43, 82]
```

```text
Input:  nums = [5, 1, 1, 2, 0, 0]
Output: [0, 0, 1, 1, 2, 5]
```

```text
Input:  nums = [5, 2, 3, 1]
Output: [1, 2, 3, 5]
```

## Constraints

- `1 <= nums.length <= 5 * 10^4`
- `-5 * 10^4 <= nums[i] <= 5 * 10^4`
- Must be O(n log n) and should avoid built-in sort.

## Intuition

Merging two **already sorted** lists is easy and linear: repeatedly take the smaller front element.
So: **divide** the array into halves until each piece has one element (a single element is sorted),
then **conquer** by merging pieces back together.

```text
split:   [38 27 43 3 | 9 82 10]
         [38 27 | 43 3]   [9 82 | 10]
         [38|27] [43|3]   [9|82]  [10]
merge:   [27 38] [3 43]   [9 82]  [10]
         [3 27 38 43]     [9 10 82]
         [3 9 10 27 38 43 82]
```

Merging `[3 27 38 43]` and `[9 10 82]`:

```text
 i→ 3  27 38 43      j→ 9 10 82      out: 3
    3 i→27 38 43     j→ 9 10 82      out: 3 9
    ...  take smaller each time ...  out: 3 9 10 27 38 43 82
```

## Approach 1: Brute Force

Use a simple O(n²) sort (bubble / insertion). With n = 5·10⁴ that's ~1.25·10⁹ operations —
**Time Limit Exceeded**.

- Time: **O(n²)**.
- Space: **O(1)**.

## Approach 2: Optimal

Top-down merge sort with one shared temp buffer:

1. `mergeSort(lo, hi)`: if `lo >= hi` return (0 or 1 element).
2. `mid = lo + (hi − lo) / 2`.
3. Recursively sort `[lo, mid]` and `[mid+1, hi]`.
4. **Merge**: pointers `i = lo`, `j = mid+1`; while both halves have elements, copy the smaller into
   `tmp` (use `<=` so the left element wins ties → **stable**). Copy any leftovers.
5. Copy `tmp[lo..hi]` back into `nums[lo..hi]`.

Optimization: if `nums[mid] <= nums[mid+1]`, the two halves are already in order — skip the merge.

## Dry Run

`nums = [5, 2, 3, 1]`

| call (lo,hi) | action | array after |
|---|---|---|
| (0,3) | split → (0,1) and (2,3) | [5,2,3,1] |
| (0,1) | split → (0,0), (1,1); merge [5] + [2] | [2,5,3,1] |
| (2,3) | split → (2,2), (3,3); merge [3] + [1] | [2,5,1,3] |
| (0,3) | merge [2,5] + [1,3]: take 1, 2, 3, 5 | [1,2,3,5] |

Merge detail for the last step:

| i (left) | j (right) | compare | take | tmp |
|---|---|---|---|---|
| 2 | 1 | 2 vs 1 | 1 | [1] |
| 2 | 3 | 2 vs 3 | 2 | [1,2] |
| 5 | 3 | 5 vs 3 | 3 | [1,2,3] |
| 5 | – | right empty | 5 | [1,2,3,5] |

## Complexity

- **Time: O(n log n)** in best, average and worst case. Recurrence `T(n) = 2T(n/2) + O(n)`:
  log₂ n levels, O(n) merging work per level.
- **Space: O(n)** for the temp buffer + **O(log n)** recursion stack.
- **Stable: yes. In-place: no.**

## Edge Cases

- One element → returns immediately.
- Already sorted / reverse sorted → still O(n log n) (with the skip-merge check, sorted is O(n)).
- Many duplicates → `<=` in merge keeps stability.
- Negative numbers — nothing special.

## Follow-ups & Interview Tips

- **Count inversions:** during merge, when you take `nums[j]` from the right half, all remaining
  left elements (`mid − i + 1`) are greater → add that to the count.
- **Sort a linked list** ([Sort List](https://leetcode.com/problems/sort-list/)) — merge sort is the
  natural choice; find the middle with slow/fast pointers.
- **Bottom-up (iterative) merge sort**: merge runs of width 1, 2, 4, … — no recursion.
- **External sorting:** sort chunks that fit in RAM, then k-way merge them with a heap.

## Related Problems

- [Merge Sorted Array](https://leetcode.com/problems/merge-sorted-array/)
- [Sort List](https://leetcode.com/problems/sort-list/)
- [Count of Smaller Numbers After Self](https://leetcode.com/problems/count-of-smaller-numbers-after-self/)
- [Merge Sort (GFG)](https://www.geeksforgeeks.org/problems/merge-sort/1)
- [Quick Sort](../04-quick-sort/)
