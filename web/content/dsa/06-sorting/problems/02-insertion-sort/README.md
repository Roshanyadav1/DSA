---
title: Insertion Sort
slug: insertion-sort
difficulty: Easy
order: 2
patterns: [sorting, array]
companies: [Amazon, Microsoft, Adobe, Samsung]
leetcode: https://www.geeksforgeeks.org/problems/insertion-sort/1
visualizer: insertion-sort
---

## Problem

Sort an array of integers in ascending order **in place** using insertion sort: build the sorted
prefix one element at a time by inserting each new element into its correct position among the
elements before it.

## Examples

```text
Input:  arr = [12, 11, 13, 5, 6]
Output: [5, 6, 11, 12, 13]
```

```text
Input:  arr = [4, 3, 2, 1]
Output: [1, 2, 3, 4]
Explanation: reverse order is the worst case: every element shifts all the way to the front.
```

```text
Input:  arr = [1, 2, 3]
Output: [1, 2, 3]
Explanation: already sorted: no shifts at all (O(n)).
```

## Constraints

- `1 <= arr.length <= 10^3`
- `-10^5 <= arr[i] <= 10^5`

## Intuition

This is exactly how you sort playing cards in your hand. The left part `arr[0..i−1]` is always
sorted. Take the next card `key = arr[i]`, slide every bigger card one step to the right, and drop
`key` into the hole.

```text
sorted | unsorted
[11 12 | 13  5  6]     key = 13 → no shift
[11 12 13 | 5  6]      key = 5
           shift 13 →  [11 12 __ 13 6]
           shift 12 →  [11 __ 12 13 6]
           shift 11 →  [__ 11 12 13 6]
           drop 5   →  [5 11 12 13 | 6]
```

## Approach 1: Brute Force

Insertion via **swaps**: for each `i`, swap `arr[j]` with `arr[j−1]` while it's smaller. Correct but
does 3 assignments per step instead of 1.

- Time: **O(n²)**.
- Space: **O(1)**.

(Selection sort — repeatedly select the min — is another simple O(n²) alternative but is not adaptive.)

## Approach 2: Optimal

Insertion sort with **shifting**:

1. For `i = 1 .. n−1`:
   1. `key = arr[i]`, `j = i − 1`.
   2. While `j >= 0` and `arr[j] > key`: `arr[j+1] = arr[j]`, `j--` (shift right).
   3. `arr[j+1] = key` (insert into the hole).

Using `>` (not `>=`) stops at equal elements, keeping the sort **stable**.

## Dry Run

`arr = [12, 11, 13, 5, 6]`

| i | key | shifts | array after insert |
|---|---|---|---|
| 1 | 11 | 12 → right | [11, 12, 13, 5, 6] |
| 2 | 13 | none | [11, 12, 13, 5, 6] |
| 3 | 5 | 13, 12, 11 → right | [5, 11, 12, 13, 6] |
| 4 | 6 | 13, 12, 11 → right | [5, 6, 11, 12, 13] |

Output: **[5, 6, 11, 12, 13]**.

## Complexity

- **Time:** worst/average **O(n²)** (reverse sorted: 1+2+…+(n−1) shifts); best **O(n)** on sorted input.
  More precisely, **O(n + inversions)**.
- **Space: O(1)** — in place.
- **Stable: yes. Adaptive: yes. Online: yes** (can sort data as it arrives).

## Edge Cases

- Empty or single-element array.
- All equal elements → no shifts.
- Negative numbers and duplicates.
- Reverse sorted → worst case.

## Follow-ups & Interview Tips

- Why is it used inside `std::sort` and TimSort? Small constant factors, cache-friendly, adaptive —
  for n ≤ ~16 it beats O(n log n) sorts.
- *Binary insertion sort:* binary search the insert position → O(n log n) comparisons but still O(n²)
  moves.
- *Insertion Sort List* on a linked list ([LeetCode 147](https://leetcode.com/problems/insertion-sort-list/))
  — no shifting needed, just re-linking.
- Shell sort generalises insertion sort with gaps.

## Related Problems

- [Bubble Sort](../01-bubble-sort/)
- [Insertion Sort List](https://leetcode.com/problems/insertion-sort-list/)
- [Merge Sort](../03-merge-sort/)
- [Sort an Array](https://leetcode.com/problems/sort-an-array/)
