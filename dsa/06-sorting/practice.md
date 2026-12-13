---
title: Sorting – Practice Set
type: practice
---

## Easy

| # | Problem | Pattern | Link | Hint |
|---|---|---|---|---|
| 1 | Merge Sorted Array | Merge from the back | https://leetcode.com/problems/merge-sorted-array/ | Fill nums1 from the end to avoid overwriting. |
| 2 | Sort an Array (implement any O(n log n)) | Merge / quick sort | https://leetcode.com/problems/sort-an-array/ | Random pivot or merge sort, not bubble. |
| 3 | Bubble Sort (GFG) | Adjacent swaps | https://www.geeksforgeeks.org/problems/bubble-sort/1 | Early exit when no swaps. |
| 4 | Insertion Sort (GFG) | Shift & insert | https://www.geeksforgeeks.org/problems/insertion-sort/1 | Hold the key, shift bigger elements right. |
| 5 | Squares of a Sorted Array | Merge idea / two pointers | https://leetcode.com/problems/squares-of-a-sorted-array/ | Largest square is at one of the ends. |
| 6 | Relative Sort Array | Counting sort | https://leetcode.com/problems/relative-sort-array/ | Count array of size 1001. |
| 7 | Height Checker | Counting sort | https://leetcode.com/problems/height-checker/ | Compare with the sorted copy. |

## Medium

| # | Problem | Pattern | Link | Hint |
|---|---|---|---|---|
| 1 | Sort Colors | Dutch National Flag | https://leetcode.com/problems/sort-colors/ | low / mid / high pointers. |
| 2 | Kth Largest Element in an Array | Quickselect | https://leetcode.com/problems/kth-largest-element-in-an-array/ | Partition, recurse into one side only. |
| 3 | Merge Intervals | Sort then sweep | https://leetcode.com/problems/merge-intervals/ | Sort by start. |
| 4 | Largest Number | Custom comparator | https://leetcode.com/problems/largest-number/ | Compare `a+b` vs `b+a` as strings. |
| 5 | Sort List | Merge sort on linked list | https://leetcode.com/problems/sort-list/ | Split with slow/fast pointers. |
| 6 | Sort Characters By Frequency | Bucket sort | https://leetcode.com/problems/sort-characters-by-frequency/ | Bucket index = frequency. |
| 7 | Wiggle Sort II | Quickselect + 3-way partition | https://leetcode.com/problems/wiggle-sort-ii/ | Find median first. |
| 8 | H-Index | Sort or counting | https://leetcode.com/problems/h-index/ | Sort descending, find last `c[i] >= i+1`. |

## Hard

| # | Problem | Pattern | Link | Hint |
|---|---|---|---|---|
| 1 | Count of Smaller Numbers After Self | Merge sort with indices | https://leetcode.com/problems/count-of-smaller-numbers-after-self/ | Count right elements that jump ahead during merge. |
| 2 | Reverse Pairs | Merge sort counting | https://leetcode.com/problems/reverse-pairs/ | Count `a[i] > 2*a[j]` before merging. |
| 3 | Count Inversions (GFG) | Merge sort counting | https://www.geeksforgeeks.org/problems/inversion-of-array-1587115620/1 | When taking from right, add `mid - i + 1`. |
| 4 | Maximum Gap | Bucket / radix sort | https://leetcode.com/problems/maximum-gap/ | Pigeonhole: answer is between buckets. |
| 5 | Count of Range Sum | Merge sort on prefix sums | https://leetcode.com/problems/count-of-range-sum/ | Two moving pointers inside merge. |
| 6 | First Missing Positive | Cyclic sort | https://leetcode.com/problems/first-missing-positive/ | Place value v at index v−1. |

## Revision Plan

| Day | What to do |
|---|---|
| Day 1 | Implement bubble, insertion, merge, quick sort from scratch; test on random arrays vs `std::sort`. Easy 1, 5. |
| Day 3 | Recreate the comparison table from memory. Medium 1–4 (Sort Colors, Quickselect, Merge Intervals, Largest Number). |
| Day 7 | Medium 5–8; Hard 3 (Count Inversions) to master merge-step counting. |
| Day 21 | Hard 1 and 2 under a timer; re-implement quick sort and merge sort in under 10 minutes each. |
