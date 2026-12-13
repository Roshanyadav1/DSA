---
title: Concept-wise Practice Sheet
summary: 263 hand-picked classic problems in 21 concepts, from basics to DP, each with LeetCode and GFG links.
---

# Concept-wise Practice Sheet

One concept at a time: finish all the problems in a concept, then move on. Inside each concept, problems go **Easy → Hard**.

> **About Striver's sheets:** this sheet follows the same *concept-by-concept* order that Striver's sheets made popular. For the original, official lists, with videos and tracking, use takeUforward:
> [Striver's A2Z DSA Sheet](https://takeuforward.org/strivers-a2z-dsa-course/strivers-a2z-dsa-course-sheet-2) · [Striver's SDE Sheet](https://takeuforward.org/interviews/strivers-sde-sheet-top-coding-interview-problems).
> This page is our own selection of classic problems, so many of them overlap with those sheets.

**Columns:** *LeetCode* and *GFG* open the problem to solve. *Learn* opens our step-by-step explanation when we have one. Every GFG link was checked.

## Step 1: Basics: Math & Logic

_Warm up with digits, divisors and primes. These build loop and complexity intuition._

| # | Problem | Level | LeetCode | GFG | Learn |
|---|---|---|---|---|---|
| 1 | Count Digits | Easy | — | [Solve ↗](https://www.geeksforgeeks.org/problems/count-digits5716/1) | [📖 Learn](../dsa/00-foundations/problems/01-count-digits/) |
| 2 | Palindrome Number | Easy | [Solve ↗](https://leetcode.com/problems/palindrome-number/) | [Solve ↗](https://www.geeksforgeeks.org/problems/palindrome0746/1) |  |
| 3 | GCD of Two Numbers | Easy | — | [Solve ↗](https://www.geeksforgeeks.org/problems/gcd-of-two-numbers3459/1) | [📖 Learn](../dsa/00-foundations/problems/03-gcd-euclid/) |
| 4 | Armstrong Numbers | Easy | — | [Solve ↗](https://www.geeksforgeeks.org/problems/armstrong-numbers2727/1) |  |
| 5 | Sum of All Divisors from 1 to N | Easy | — | [Solve ↗](https://www.geeksforgeeks.org/problems/sum-of-all-divisors-from-1-to-n4738/1) |  |
| 6 | Prime Number | Easy | — | [Solve ↗](https://www.geeksforgeeks.org/problems/prime-number2314/1) | [📖 Learn](../dsa/00-foundations/problems/02-check-prime/) |
| 7 | Fibonacci Number | Easy | [Solve ↗](https://leetcode.com/problems/fibonacci-number/) | — | [📖 Learn](../dsa/00-foundations/problems/04-fibonacci-recursion/) |
| 8 | Reverse Integer | Medium | [Solve ↗](https://leetcode.com/problems/reverse-integer/) | — | [📖 Learn](../dsa/00-foundations/problems/05-reverse-integer/) |
| 9 | Count Primes (Sieve) | Medium | [Solve ↗](https://leetcode.com/problems/count-primes/) | — |  |
| 10 | Pow(x, n) | Medium | [Solve ↗](https://leetcode.com/problems/powx-n/) | — | [📖 Learn](../FTP%20Plan/05-recursion-backtracking/114-power-function/) |

## Step 2: Basic Recursion

_Learn to trust the recursive call: base case + smaller problem._

| # | Problem | Level | LeetCode | GFG | Learn |
|---|---|---|---|---|---|
| 1 | Print 1 to N Without Loops | Easy | — | [Solve ↗](https://www.geeksforgeeks.org/problems/print-1-to-n-without-using-loops-1587115620/1) |  |
| 2 | Factorial | Easy | — | [Solve ↗](https://www.geeksforgeeks.org/problems/factorial5739/1) | [📖 Learn](../FTP%20Plan/05-recursion-backtracking/111-factorial-of-a-number/) |
| 3 | Reverse an Array | Easy | — | [Solve ↗](https://www.geeksforgeeks.org/problems/reverse-an-array/1) | [📖 Learn](../FTP%20Plan/01-arrays/003-reverse-an-array/) |
| 4 | Valid Palindrome | Easy | [Solve ↗](https://leetcode.com/problems/valid-palindrome/) | — | [📖 Learn](../dsa/02-strings/problems/01-valid-palindrome/) |
| 5 | Power of Two (recursive) | Easy | [Solve ↗](https://leetcode.com/problems/power-of-two/) | — | [📖 Learn](../dsa/18-bit-manipulation/problems/04-power-of-two/) |

## Step 3: Hashing

_Trade memory for speed: count and look things up in O(1)._

| # | Problem | Level | LeetCode | GFG | Learn |
|---|---|---|---|---|---|
| 1 | Frequency of Array Elements | Easy | — | [Solve ↗](https://www.geeksforgeeks.org/problems/frequency-of-array-elements-1587115620/1) | [📖 Learn](../FTP%20Plan/01-arrays/004-find-the-frequency-of-elements/) |
| 2 | Two Sum | Easy | [Solve ↗](https://leetcode.com/problems/two-sum/) | [Solve ↗](https://www.geeksforgeeks.org/problems/key-pair5616/1) | [📖 Learn](../dsa/03-hashing/problems/01-two-sum/) |
| 3 | Contains Duplicate | Easy | [Solve ↗](https://leetcode.com/problems/contains-duplicate/) | — | [📖 Learn](../dsa/03-hashing/problems/02-contains-duplicate/) |
| 4 | Valid Anagram | Easy | [Solve ↗](https://leetcode.com/problems/valid-anagram/) | [Solve ↗](https://www.geeksforgeeks.org/problems/anagram-1587115620/1) | [📖 Learn](../dsa/02-strings/problems/02-valid-anagram/) |
| 5 | Group Anagrams | Medium | [Solve ↗](https://leetcode.com/problems/group-anagrams/) | — | [📖 Learn](../dsa/03-hashing/problems/03-group-anagrams/) |
| 6 | Longest Consecutive Sequence | Medium | [Solve ↗](https://leetcode.com/problems/longest-consecutive-sequence/) | [Solve ↗](https://www.geeksforgeeks.org/problems/longest-consecutive-subsequence2449/1) | [📖 Learn](../dsa/03-hashing/problems/04-longest-consecutive-sequence/) |
| 7 | Subarray Sum Equals K | Medium | [Solve ↗](https://leetcode.com/problems/subarray-sum-equals-k/) | [Solve ↗](https://www.geeksforgeeks.org/problems/subarrays-with-sum-k/1) | [📖 Learn](../dsa/03-hashing/problems/05-subarray-sum-equals-k/) |

## Step 4: Sorting

_Know how the classic sorts work, then use sorting as a tool._

| # | Problem | Level | LeetCode | GFG | Learn |
|---|---|---|---|---|---|
| 1 | Bubble Sort | Easy | — | [Solve ↗](https://www.geeksforgeeks.org/problems/bubble-sort/1) | [📖 Learn](../dsa/06-sorting/problems/01-bubble-sort/) |
| 2 | Selection Sort | Easy | — | [Solve ↗](https://www.geeksforgeeks.org/problems/selection-sort/1) |  |
| 3 | Insertion Sort | Easy | — | [Solve ↗](https://www.geeksforgeeks.org/problems/insertion-sort/1) | [📖 Learn](../dsa/06-sorting/problems/02-insertion-sort/) |
| 4 | Merge Sort | Medium | [Solve ↗](https://leetcode.com/problems/sort-an-array/) | [Solve ↗](https://www.geeksforgeeks.org/problems/merge-sort/1) | [📖 Learn](../dsa/06-sorting/problems/03-merge-sort/) |
| 5 | Quick Sort | Medium | — | [Solve ↗](https://www.geeksforgeeks.org/problems/quick-sort/1) | [📖 Learn](../dsa/06-sorting/problems/04-quick-sort/) |
| 6 | Sort Colors (0s, 1s, 2s) | Medium | [Solve ↗](https://leetcode.com/problems/sort-colors/) | [Solve ↗](https://www.geeksforgeeks.org/problems/sort-an-array-of-0s-1s-and-2s4231/1) | [📖 Learn](../dsa/06-sorting/problems/05-sort-colors/) |
| 7 | Merge Intervals | Medium | [Solve ↗](https://leetcode.com/problems/merge-intervals/) | [Solve ↗](https://www.geeksforgeeks.org/problems/overlapping-intervals--170633/1) | [📖 Learn](../dsa/01-arrays/problems/06-merge-intervals/) |

## Step 5: Arrays: Easy

_Traverse, compare and rearrange in place._

| # | Problem | Level | LeetCode | GFG | Learn |
|---|---|---|---|---|---|
| 1 | Largest Element in Array | Easy | — | [Solve ↗](https://www.geeksforgeeks.org/problems/largest-element-in-array4009/1) | [📖 Learn](../FTP%20Plan/01-arrays/001-find-the-largest-element-in-an-array/) |
| 2 | Second Largest Element | Easy | — | [Solve ↗](https://www.geeksforgeeks.org/problems/second-largest3735/1) | [📖 Learn](../FTP%20Plan/01-arrays/008-find-the-second-largest-element/) |
| 3 | Check if Array Is Sorted and Rotated | Easy | [Solve ↗](https://leetcode.com/problems/check-if-array-is-sorted-and-rotated/) | — |  |
| 4 | Remove Duplicates from Sorted Array | Easy | [Solve ↗](https://leetcode.com/problems/remove-duplicates-from-sorted-array/) | [Solve ↗](https://www.geeksforgeeks.org/problems/remove-duplicate-elements-from-sorted-array/1) | [📖 Learn](../dsa/04-two-pointers/problems/01-remove-duplicates-sorted-array/) |
| 5 | Move Zeroes | Easy | [Solve ↗](https://leetcode.com/problems/move-zeroes/) | [Solve ↗](https://www.geeksforgeeks.org/problems/move-all-zeroes-to-end-of-array0751/1) | [📖 Learn](../dsa/01-arrays/problems/02-move-zeroes/) |
| 6 | Missing Number | Easy | [Solve ↗](https://leetcode.com/problems/missing-number/) | [Solve ↗](https://www.geeksforgeeks.org/problems/missing-number-in-array1416/1) | [📖 Learn](../FTP%20Plan/01-arrays/010-find-missing-number-in-1-to-n/) |
| 7 | Max Consecutive Ones | Easy | [Solve ↗](https://leetcode.com/problems/max-consecutive-ones/) | — |  |
| 8 | Single Number | Easy | [Solve ↗](https://leetcode.com/problems/single-number/) | — | [📖 Learn](../dsa/18-bit-manipulation/problems/01-single-number/) |
| 9 | Union of Two Sorted Arrays | Easy | — | [Solve ↗](https://www.geeksforgeeks.org/problems/union-of-two-sorted-arrays-1587115621/1) | [📖 Learn](../FTP%20Plan/01-arrays/023-union-and-intersection-of-arrays/) |
| 10 | Rotate Array | Medium | [Solve ↗](https://leetcode.com/problems/rotate-array/) | — | [📖 Learn](../dsa/01-arrays/problems/05-rotate-array/) |

## Step 6: Arrays: Medium

_Kadane, prefix ideas and matrix manipulation._

| # | Problem | Level | LeetCode | GFG | Learn |
|---|---|---|---|---|---|
| 1 | Majority Element | Easy | [Solve ↗](https://leetcode.com/problems/majority-element/) | [Solve ↗](https://www.geeksforgeeks.org/problems/majority-element-1587115620/1) | [📖 Learn](../FTP%20Plan/01-arrays/013-find-majority-element/) |
| 2 | Best Time to Buy and Sell Stock | Easy | [Solve ↗](https://leetcode.com/problems/best-time-to-buy-and-sell-stock/) | [Solve ↗](https://www.geeksforgeeks.org/problems/buy-stock-2/1) | [📖 Learn](../dsa/01-arrays/problems/03-best-time-to-buy-sell-stock/) |
| 3 | Leaders in an Array | Easy | — | [Solve ↗](https://www.geeksforgeeks.org/problems/leaders-in-an-array-1587115620/1) | [📖 Learn](../FTP%20Plan/01-arrays/020-leaders-in-an-array/) |
| 4 | Maximum Subarray (Kadane) | Medium | [Solve ↗](https://leetcode.com/problems/maximum-subarray/) | [Solve ↗](https://www.geeksforgeeks.org/problems/kadanes-algorithm-1587115620/1) | [📖 Learn](../dsa/01-arrays/problems/04-maximum-subarray/) |
| 5 | Rearrange Array Elements by Sign | Medium | [Solve ↗](https://leetcode.com/problems/rearrange-array-elements-by-sign/) | — |  |
| 6 | Next Permutation | Medium | [Solve ↗](https://leetcode.com/problems/next-permutation/) | [Solve ↗](https://www.geeksforgeeks.org/problems/next-permutation5226/1) |  |
| 7 | Set Matrix Zeroes | Medium | [Solve ↗](https://leetcode.com/problems/set-matrix-zeroes/) | [Solve ↗](https://www.geeksforgeeks.org/problems/set-matrix-zeroes/1) |  |
| 8 | Rotate Image | Medium | [Solve ↗](https://leetcode.com/problems/rotate-image/) | — |  |
| 9 | Spiral Matrix | Medium | [Solve ↗](https://leetcode.com/problems/spiral-matrix/) | [Solve ↗](https://www.geeksforgeeks.org/problems/spirally-traversing-a-matrix-1587115621/1) |  |
| 10 | Product of Array Except Self | Medium | [Solve ↗](https://leetcode.com/problems/product-of-array-except-self/) | [Solve ↗](https://www.geeksforgeeks.org/problems/product-array-puzzle4525/1) |  |

## Step 7: Arrays: Hard

_Combine patterns: sorting + two pointers, merge-sort counting, voting._

| # | Problem | Level | LeetCode | GFG | Learn |
|---|---|---|---|---|---|
| 1 | Pascal's Triangle | Easy | [Solve ↗](https://leetcode.com/problems/pascals-triangle/) | — |  |
| 2 | Merge Sorted Array | Easy | [Solve ↗](https://leetcode.com/problems/merge-sorted-array/) | — | [📖 Learn](../FTP%20Plan/01-arrays/022-merge-two-sorted-arrays/) |
| 3 | Majority Element II | Medium | [Solve ↗](https://leetcode.com/problems/majority-element-ii/) | — |  |
| 4 | 3Sum | Medium | [Solve ↗](https://leetcode.com/problems/3sum/) | — | [📖 Learn](../dsa/04-two-pointers/problems/04-three-sum/) |
| 5 | 4Sum | Medium | [Solve ↗](https://leetcode.com/problems/4sum/) | — |  |
| 6 | Largest Subarray with 0 Sum | Medium | — | [Solve ↗](https://www.geeksforgeeks.org/problems/largest-subarray-with-0-sum/1) |  |
| 7 | Find the Duplicate Number | Medium | [Solve ↗](https://leetcode.com/problems/find-the-duplicate-number/) | — | [📖 Learn](../FTP%20Plan/01-arrays/021-find-duplicate-number/) |
| 8 | Maximum Product Subarray | Medium | [Solve ↗](https://leetcode.com/problems/maximum-product-subarray/) | [Solve ↗](https://www.geeksforgeeks.org/problems/maximum-product-subarray3604/1) | [📖 Learn](../FTP%20Plan/01-arrays/025-maximum-product-subarray/) |
| 9 | Count Inversions | Hard | — | [Solve ↗](https://www.geeksforgeeks.org/problems/inversion-of-array-1587115620/1) | [📖 Learn](../FTP%20Plan/01-arrays/029-count-inversions-in-array/) |
| 10 | Reverse Pairs | Hard | [Solve ↗](https://leetcode.com/problems/reverse-pairs/) | — |  |

## Step 8: Binary Search

_Halve the search space, on arrays and on the answer itself._

| # | Problem | Level | LeetCode | GFG | Learn |
|---|---|---|---|---|---|
| 1 | Binary Search | Easy | [Solve ↗](https://leetcode.com/problems/binary-search/) | [Solve ↗](https://www.geeksforgeeks.org/problems/binary-search-1587115620/1) | [📖 Learn](../dsa/07-binary-search/problems/01-binary-search/) |
| 2 | Search Insert Position | Easy | [Solve ↗](https://leetcode.com/problems/search-insert-position/) | — |  |
| 3 | Sqrt(x) | Easy | [Solve ↗](https://leetcode.com/problems/sqrtx/) | [Solve ↗](https://www.geeksforgeeks.org/problems/square-root/1) | [📖 Learn](../FTP%20Plan/06-searching-sorting/134-find-square-root-using-binary-search/) |
| 4 | First and Last Position | Medium | [Solve ↗](https://leetcode.com/problems/find-first-and-last-position-of-element-in-sorted-array/) | [Solve ↗](https://www.geeksforgeeks.org/problems/first-and-last-occurrences-of-x3116/1) | [📖 Learn](../dsa/07-binary-search/problems/02-first-last-position/) |
| 5 | Search in Rotated Sorted Array | Medium | [Solve ↗](https://leetcode.com/problems/search-in-rotated-sorted-array/) | — | [📖 Learn](../dsa/07-binary-search/problems/03-search-rotated-sorted-array/) |
| 6 | Find Minimum in Rotated Sorted Array | Medium | [Solve ↗](https://leetcode.com/problems/find-minimum-in-rotated-sorted-array/) | — |  |
| 7 | Single Element in a Sorted Array | Medium | [Solve ↗](https://leetcode.com/problems/single-element-in-a-sorted-array/) | — |  |
| 8 | Find Peak Element | Medium | [Solve ↗](https://leetcode.com/problems/find-peak-element/) | [Solve ↗](https://www.geeksforgeeks.org/problems/peak-element/1) | [📖 Learn](../dsa/07-binary-search/problems/04-find-peak-element/) |
| 9 | Koko Eating Bananas | Medium | [Solve ↗](https://leetcode.com/problems/koko-eating-bananas/) | [Solve ↗](https://www.geeksforgeeks.org/problems/koko-eating-bananas/1) | [📖 Learn](../dsa/07-binary-search/problems/05-koko-eating-bananas/) |
| 10 | Capacity to Ship Packages Within D Days | Medium | [Solve ↗](https://leetcode.com/problems/capacity-to-ship-packages-within-d-days/) | [Solve ↗](https://www.geeksforgeeks.org/problems/capacity-to-ship-packages-within-d-days/1) |  |
| 11 | Search a 2D Matrix | Medium | [Solve ↗](https://leetcode.com/problems/search-a-2d-matrix/) | — |  |
| 12 | Aggressive Cows | Hard | — | [Solve ↗](https://www.geeksforgeeks.org/problems/aggressive-cows/1) | [📖 Learn](../FTP%20Plan/06-searching-sorting/138-aggressive-cows/) |
| 13 | Allocate Minimum Pages (Book Allocation) | Hard | — | [Solve ↗](https://www.geeksforgeeks.org/problems/allocate-minimum-number-of-pages0937/1) | [📖 Learn](../FTP%20Plan/06-searching-sorting/139-book-allocation-problem/) |
| 14 | Median of Two Sorted Arrays | Hard | [Solve ↗](https://leetcode.com/problems/median-of-two-sorted-arrays/) | — | [📖 Learn](../FTP%20Plan/06-searching-sorting/136-median-of-two-sorted-arrays/) |

## Step 9: Strings

_Character counting, two pointers and pattern matching._

| # | Problem | Level | LeetCode | GFG | Learn |
|---|---|---|---|---|---|
| 1 | Longest Common Prefix | Easy | [Solve ↗](https://leetcode.com/problems/longest-common-prefix/) | [Solve ↗](https://www.geeksforgeeks.org/problems/longest-common-prefix-in-an-array5129/1) | [📖 Learn](../dsa/02-strings/problems/03-longest-common-prefix/) |
| 2 | Isomorphic Strings | Easy | [Solve ↗](https://leetcode.com/problems/isomorphic-strings/) | [Solve ↗](https://www.geeksforgeeks.org/problems/isomorphic-strings-1587115620/1) |  |
| 3 | Rotate String | Easy | [Solve ↗](https://leetcode.com/problems/rotate-string/) | — | [📖 Learn](../FTP%20Plan/02-strings/050-check-the-rotation-of-another-string/) |
| 4 | Roman to Integer | Easy | [Solve ↗](https://leetcode.com/problems/roman-to-integer/) | [Solve ↗](https://www.geeksforgeeks.org/problems/roman-number-to-integer3201/1) |  |
| 5 | First Occurrence in a String (KMP) | Easy | [Solve ↗](https://leetcode.com/problems/find-the-index-of-the-first-occurrence-in-a-string/) | — | [📖 Learn](../FTP%20Plan/02-strings/060-z-algorithm-kmp-pattern-searching/) |
| 6 | Reverse Words in a String | Medium | [Solve ↗](https://leetcode.com/problems/reverse-words-in-a-string/) | — | [📖 Learn](../dsa/02-strings/problems/04-reverse-words-in-string/) |
| 7 | Sort Characters by Frequency | Medium | [Solve ↗](https://leetcode.com/problems/sort-characters-by-frequency/) | — |  |
| 8 | String to Integer (atoi) | Medium | [Solve ↗](https://leetcode.com/problems/string-to-integer-atoi/) | [Solve ↗](https://www.geeksforgeeks.org/problems/implement-atoi/1) | [📖 Learn](../FTP%20Plan/02-strings/048-convert-string-to-integer/) |
| 9 | Longest Palindromic Substring | Medium | [Solve ↗](https://leetcode.com/problems/longest-palindromic-substring/) | — | [📖 Learn](../FTP%20Plan/02-strings/051-longest-palindromic-substring/) |
| 10 | Count and Say | Medium | [Solve ↗](https://leetcode.com/problems/count-and-say/) | — | [📖 Learn](../FTP%20Plan/02-strings/058-count-and-say-problem/) |
| 11 | Minimum Window Substring | Hard | [Solve ↗](https://leetcode.com/problems/minimum-window-substring/) | — | [📖 Learn](../FTP%20Plan/02-strings/055-minimum-window-substring/) |

## Step 10: Linked List

_Pointer manipulation: dummy nodes, fast/slow and in-place reversal._

| # | Problem | Level | LeetCode | GFG | Learn |
|---|---|---|---|---|---|
| 1 | Reverse Linked List | Easy | [Solve ↗](https://leetcode.com/problems/reverse-linked-list/) | [Solve ↗](https://www.geeksforgeeks.org/problems/reverse-a-linked-list/1) | [📖 Learn](../dsa/09-linked-list/problems/01-reverse-linked-list/) |
| 2 | Middle of the Linked List | Easy | [Solve ↗](https://leetcode.com/problems/middle-of-the-linked-list/) | — | [📖 Learn](../dsa/09-linked-list/problems/04-middle-of-linked-list/) |
| 3 | Linked List Cycle | Easy | [Solve ↗](https://leetcode.com/problems/linked-list-cycle/) | — | [📖 Learn](../dsa/09-linked-list/problems/02-linked-list-cycle/) |
| 4 | Merge Two Sorted Lists | Easy | [Solve ↗](https://leetcode.com/problems/merge-two-sorted-lists/) | — | [📖 Learn](../dsa/09-linked-list/problems/03-merge-two-sorted-lists/) |
| 5 | Palindrome Linked List | Easy | [Solve ↗](https://leetcode.com/problems/palindrome-linked-list/) | — | [📖 Learn](../FTP%20Plan/03-linked-list/082-check-palindrome-linked-list/) |
| 6 | Intersection of Two Linked Lists | Easy | [Solve ↗](https://leetcode.com/problems/intersection-of-two-linked-lists/) | — | [📖 Learn](../FTP%20Plan/03-linked-list/078-intersection-point-of-two-linked-lists/) |
| 7 | Linked List Cycle II | Medium | [Solve ↗](https://leetcode.com/problems/linked-list-cycle-ii/) | — |  |
| 8 | Remove Nth Node From End of List | Medium | [Solve ↗](https://leetcode.com/problems/remove-nth-node-from-end-of-list/) | — | [📖 Learn](../dsa/09-linked-list/problems/05-remove-nth-node-from-end/) |
| 9 | Odd Even Linked List | Medium | [Solve ↗](https://leetcode.com/problems/odd-even-linked-list/) | — | [📖 Learn](../FTP%20Plan/03-linked-list/084-odd-even-linked-list/) |
| 10 | Add Two Numbers | Medium | [Solve ↗](https://leetcode.com/problems/add-two-numbers/) | — | [📖 Learn](../FTP%20Plan/03-linked-list/079-add-two-numbers-represented-by-linked-lists/) |
| 11 | Sort List | Medium | [Solve ↗](https://leetcode.com/problems/sort-list/) | — | [📖 Learn](../FTP%20Plan/03-linked-list/087-sort-a-linked-list/) |
| 12 | Rotate List | Medium | [Solve ↗](https://leetcode.com/problems/rotate-list/) | — | [📖 Learn](../FTP%20Plan/03-linked-list/081-rotate-linked-list/) |
| 13 | Copy List with Random Pointer | Medium | [Solve ↗](https://leetcode.com/problems/copy-list-with-random-pointer/) | — | [📖 Learn](../FTP%20Plan/03-linked-list/085-clone-linked-list-with-random-pointers/) |
| 14 | Flattening a Linked List | Medium | — | [Solve ↗](https://www.geeksforgeeks.org/problems/flattening-a-linked-list/1) | [📖 Learn](../FTP%20Plan/03-linked-list/080-flatten-a-linked-list/) |
| 15 | Reverse Nodes in k-Group | Hard | [Solve ↗](https://leetcode.com/problems/reverse-nodes-in-k-group/) | — | [📖 Learn](../FTP%20Plan/03-linked-list/088-reverse-nodes-in-k-group/) |

## Step 11: Recursion & Backtracking

_Choose → explore → un-choose._

| # | Problem | Level | LeetCode | GFG | Learn |
|---|---|---|---|---|---|
| 1 | Subsets | Medium | [Solve ↗](https://leetcode.com/problems/subsets/) | — | [📖 Learn](../dsa/08-recursion-backtracking/problems/01-subsets/) |
| 2 | Subsets II | Medium | [Solve ↗](https://leetcode.com/problems/subsets-ii/) | — |  |
| 3 | Combination Sum | Medium | [Solve ↗](https://leetcode.com/problems/combination-sum/) | — | [📖 Learn](../dsa/08-recursion-backtracking/problems/03-combination-sum/) |
| 4 | Combination Sum II | Medium | [Solve ↗](https://leetcode.com/problems/combination-sum-ii/) | — |  |
| 5 | Permutations | Medium | [Solve ↗](https://leetcode.com/problems/permutations/) | — | [📖 Learn](../dsa/08-recursion-backtracking/problems/02-permutations/) |
| 6 | Generate Parentheses | Medium | [Solve ↗](https://leetcode.com/problems/generate-parentheses/) | — | [📖 Learn](../FTP%20Plan/05-recursion-backtracking/121-generate-balanced-parentheses/) |
| 7 | Letter Combinations of a Phone Number | Medium | [Solve ↗](https://leetcode.com/problems/letter-combinations-of-a-phone-number/) | — |  |
| 8 | Palindrome Partitioning | Medium | [Solve ↗](https://leetcode.com/problems/palindrome-partitioning/) | — | [📖 Learn](../FTP%20Plan/02-strings/068-palindrome-partitioning/) |
| 9 | Word Search | Medium | [Solve ↗](https://leetcode.com/problems/word-search/) | [Solve ↗](https://www.geeksforgeeks.org/problems/word-search/1) | [📖 Learn](../dsa/08-recursion-backtracking/problems/04-word-search/) |
| 10 | Rat in a Maze | Medium | — | [Solve ↗](https://www.geeksforgeeks.org/problems/rat-in-a-maze-problem/1) | [📖 Learn](../FTP%20Plan/05-recursion-backtracking/118-rat-in-a-maze/) |
| 11 | M-Coloring Problem | Medium | — | [Solve ↗](https://www.geeksforgeeks.org/problems/m-coloring-problem-1587115620/1) | [📖 Learn](../FTP%20Plan/05-recursion-backtracking/129-m-coloring-problem/) |
| 12 | N-Queens | Hard | [Solve ↗](https://leetcode.com/problems/n-queens/) | — | [📖 Learn](../dsa/08-recursion-backtracking/problems/05-n-queens/) |
| 13 | Sudoku Solver | Hard | [Solve ↗](https://leetcode.com/problems/sudoku-solver/) | [Solve ↗](https://www.geeksforgeeks.org/problems/solve-the-sudoku-1587115621/1) | [📖 Learn](../FTP%20Plan/05-recursion-backtracking/120-sudoku-solver/) |

## Step 12: Bit Manipulation

_XOR tricks and bit counting._

| # | Problem | Level | LeetCode | GFG | Learn |
|---|---|---|---|---|---|
| 1 | Number of 1 Bits | Easy | [Solve ↗](https://leetcode.com/problems/number-of-1-bits/) | — | [📖 Learn](../dsa/18-bit-manipulation/problems/02-number-of-1-bits/) |
| 2 | Counting Bits | Easy | [Solve ↗](https://leetcode.com/problems/counting-bits/) | — | [📖 Learn](../dsa/18-bit-manipulation/problems/03-counting-bits/) |
| 3 | Minimum Bit Flips to Convert Number | Easy | [Solve ↗](https://leetcode.com/problems/minimum-bit-flips-to-convert-number/) | — |  |
| 4 | Single Number II | Medium | [Solve ↗](https://leetcode.com/problems/single-number-ii/) | — |  |
| 5 | Single Number III | Medium | [Solve ↗](https://leetcode.com/problems/single-number-iii/) | — |  |
| 6 | Divide Two Integers | Medium | [Solve ↗](https://leetcode.com/problems/divide-two-integers/) | — |  |

## Step 13: Stack & Queue

_LIFO/FIFO, monotonic stacks and design problems._

| # | Problem | Level | LeetCode | GFG | Learn |
|---|---|---|---|---|---|
| 1 | Valid Parentheses | Easy | [Solve ↗](https://leetcode.com/problems/valid-parentheses/) | [Solve ↗](https://www.geeksforgeeks.org/problems/parenthesis-checker2744/1) | [📖 Learn](../dsa/10-stack-queue/problems/01-valid-parentheses/) |
| 2 | Implement Queue using Stacks | Easy | [Solve ↗](https://leetcode.com/problems/implement-queue-using-stacks/) | — | [📖 Learn](../dsa/10-stack-queue/problems/03-implement-queue-using-stacks/) |
| 3 | Implement Stack using Queues | Easy | [Solve ↗](https://leetcode.com/problems/implement-stack-using-queues/) | — | [📖 Learn](../FTP%20Plan/04-stack-queue/093-implement-stack-using-queues/) |
| 4 | Next Greater Element I | Easy | [Solve ↗](https://leetcode.com/problems/next-greater-element-i/) | — | [📖 Learn](../dsa/10-stack-queue/problems/02-next-greater-element/) |
| 5 | Min Stack | Medium | [Solve ↗](https://leetcode.com/problems/min-stack/) | — | [📖 Learn](../dsa/10-stack-queue/problems/04-min-stack/) |
| 6 | Next Greater Element II | Medium | [Solve ↗](https://leetcode.com/problems/next-greater-element-ii/) | — |  |
| 7 | Daily Temperatures | Medium | [Solve ↗](https://leetcode.com/problems/daily-temperatures/) | — | [📖 Learn](../dsa/10-stack-queue/problems/05-daily-temperatures/) |
| 8 | Online Stock Span | Medium | [Solve ↗](https://leetcode.com/problems/online-stock-span/) | [Solve ↗](https://www.geeksforgeeks.org/problems/stock-span-problem-1587115621/1) | [📖 Learn](../FTP%20Plan/04-stack-queue/097-stock-span-problem/) |
| 9 | Asteroid Collision | Medium | [Solve ↗](https://leetcode.com/problems/asteroid-collision/) | — |  |
| 10 | LRU Cache | Medium | [Solve ↗](https://leetcode.com/problems/lru-cache/) | [Solve ↗](https://www.geeksforgeeks.org/problems/lru-cache/1) | [📖 Learn](../FTP%20Plan/03-linked-list/090-lru-cache/) |
| 11 | The Celebrity Problem | Medium | — | [Solve ↗](https://www.geeksforgeeks.org/problems/the-celebrity-problem/1) | [📖 Learn](../FTP%20Plan/04-stack-queue/108-celebrity-problem/) |
| 12 | Largest Rectangle in Histogram | Hard | [Solve ↗](https://leetcode.com/problems/largest-rectangle-in-histogram/) | — | [📖 Learn](../FTP%20Plan/04-stack-queue/101-largest-rectangle-in-histogram/) |
| 13 | Sliding Window Maximum | Hard | [Solve ↗](https://leetcode.com/problems/sliding-window-maximum/) | — | [📖 Learn](../dsa/05-sliding-window/problems/05-sliding-window-maximum/) |
| 14 | Trapping Rain Water | Hard | [Solve ↗](https://leetcode.com/problems/trapping-rain-water/) | [Solve ↗](https://www.geeksforgeeks.org/problems/trapping-rain-water-1587115621/1) | [📖 Learn](../dsa/04-two-pointers/problems/05-trapping-rain-water/) |
| 15 | LFU Cache | Hard | [Solve ↗](https://leetcode.com/problems/lfu-cache/) | — | [📖 Learn](../FTP%20Plan/04-stack-queue/105-implement-lfu-cache/) |

## Step 14: Sliding Window & Two Pointers

_Grow the window, shrink when invalid._

| # | Problem | Level | LeetCode | GFG | Learn |
|---|---|---|---|---|---|
| 1 | Longest Substring Without Repeating Characters | Medium | [Solve ↗](https://leetcode.com/problems/longest-substring-without-repeating-characters/) | — | [📖 Learn](../dsa/05-sliding-window/problems/02-longest-substring-without-repeating/) |
| 2 | Container With Most Water | Medium | [Solve ↗](https://leetcode.com/problems/container-with-most-water/) | [Solve ↗](https://www.geeksforgeeks.org/problems/container-with-most-water/1) | [📖 Learn](../dsa/04-two-pointers/problems/03-container-with-most-water/) |
| 3 | Max Consecutive Ones III | Medium | [Solve ↗](https://leetcode.com/problems/max-consecutive-ones-iii/) | — |  |
| 4 | Fruit Into Baskets | Medium | [Solve ↗](https://leetcode.com/problems/fruit-into-baskets/) | — |  |
| 5 | Longest Repeating Character Replacement | Medium | [Solve ↗](https://leetcode.com/problems/longest-repeating-character-replacement/) | [Solve ↗](https://www.geeksforgeeks.org/problems/longest-repeating-character-replacement/1) | [📖 Learn](../FTP%20Plan/02-strings/052-longest-repeating-character-replacement/) |
| 6 | Binary Subarrays With Sum | Medium | [Solve ↗](https://leetcode.com/problems/binary-subarrays-with-sum/) | — |  |
| 7 | Count Number of Nice Subarrays | Medium | [Solve ↗](https://leetcode.com/problems/count-number-of-nice-subarrays/) | — |  |
| 8 | Number of Substrings Containing All Three Characters | Medium | [Solve ↗](https://leetcode.com/problems/number-of-substrings-containing-all-three-characters/) | — |  |
| 9 | Maximum Points You Can Obtain from Cards | Medium | [Solve ↗](https://leetcode.com/problems/maximum-points-you-can-obtain-from-cards/) | — |  |
| 10 | Subarrays with K Different Integers | Hard | [Solve ↗](https://leetcode.com/problems/subarrays-with-k-different-integers/) | [Solve ↗](https://www.geeksforgeeks.org/problems/subarrays-with-k-different-integers/1) |  |

## Step 15: Heaps

_Always know the smallest or largest, fast._

| # | Problem | Level | LeetCode | GFG | Learn |
|---|---|---|---|---|---|
| 1 | Kth Largest Element in an Array | Medium | [Solve ↗](https://leetcode.com/problems/kth-largest-element-in-an-array/) | — | [📖 Learn](../dsa/13-heaps/problems/01-kth-largest-element/) |
| 2 | Kth Smallest Element | Medium | — | [Solve ↗](https://www.geeksforgeeks.org/problems/kth-smallest-element5635/1) | [📖 Learn](../FTP%20Plan/01-arrays/035-kth-smallest-element/) |
| 3 | K Closest Points to Origin | Medium | [Solve ↗](https://leetcode.com/problems/k-closest-points-to-origin/) | — |  |
| 4 | Top K Frequent Elements | Medium | [Solve ↗](https://leetcode.com/problems/top-k-frequent-elements/) | — | [📖 Learn](../dsa/13-heaps/problems/02-top-k-frequent-elements/) |
| 5 | Task Scheduler | Medium | [Solve ↗](https://leetcode.com/problems/task-scheduler/) | — |  |
| 6 | Hand of Straights | Medium | [Solve ↗](https://leetcode.com/problems/hand-of-straights/) | — |  |
| 7 | Merge k Sorted Lists | Hard | [Solve ↗](https://leetcode.com/problems/merge-k-sorted-lists/) | — | [📖 Learn](../dsa/13-heaps/problems/03-merge-k-sorted-lists/) |
| 8 | Find Median from Data Stream | Hard | [Solve ↗](https://leetcode.com/problems/find-median-from-data-stream/) | — | [📖 Learn](../dsa/13-heaps/problems/04-find-median-from-data-stream/) |

## Step 16: Greedy

_Make the locally best choice, and prove it never needs undoing._

| # | Problem | Level | LeetCode | GFG | Learn |
|---|---|---|---|---|---|
| 1 | Assign Cookies | Easy | [Solve ↗](https://leetcode.com/problems/assign-cookies/) | [Solve ↗](https://www.geeksforgeeks.org/problems/assign-cookies/1) | [📖 Learn](../dsa/16-greedy/problems/01-assign-cookies/) |
| 2 | Lemonade Change | Easy | [Solve ↗](https://leetcode.com/problems/lemonade-change/) | — |  |
| 3 | N Meetings in One Room | Easy | — | [Solve ↗](https://www.geeksforgeeks.org/problems/n-meetings-in-one-room-1587115620/1) |  |
| 4 | Jump Game | Medium | [Solve ↗](https://leetcode.com/problems/jump-game/) | — | [📖 Learn](../dsa/16-greedy/problems/02-jump-game/) |
| 5 | Jump Game II | Medium | [Solve ↗](https://leetcode.com/problems/jump-game-ii/) | [Solve ↗](https://www.geeksforgeeks.org/problems/minimum-number-of-jumps-1587115620/1) | [📖 Learn](../FTP%20Plan/09-dynamic-programming/219-minimum-jumps-to-reach-end/) |
| 6 | Non-overlapping Intervals | Medium | [Solve ↗](https://leetcode.com/problems/non-overlapping-intervals/) | [Solve ↗](https://www.geeksforgeeks.org/problems/non-overlapping-intervals/1) | [📖 Learn](../dsa/16-greedy/problems/03-non-overlapping-intervals/) |
| 7 | Insert Interval | Medium | [Solve ↗](https://leetcode.com/problems/insert-interval/) | — |  |
| 8 | Minimum Platforms | Medium | — | [Solve ↗](https://www.geeksforgeeks.org/problems/minimum-platforms-1587115620/1) | [📖 Learn](../FTP%20Plan/10-miscellaneous/232-minimum-platforms-problem/) |
| 9 | Job Sequencing Problem | Medium | — | [Solve ↗](https://www.geeksforgeeks.org/problems/job-sequencing-problem-1587115620/1) | [📖 Learn](../FTP%20Plan/10-miscellaneous/233-job-sequencing-problem/) |
| 10 | Fractional Knapsack | Medium | — | [Solve ↗](https://www.geeksforgeeks.org/problems/fractional-knapsack-1587115620/1) |  |
| 11 | Gas Station | Medium | [Solve ↗](https://leetcode.com/problems/gas-station/) | — | [📖 Learn](../dsa/16-greedy/problems/04-gas-station/) |
| 12 | Candy | Hard | [Solve ↗](https://leetcode.com/problems/candy/) | [Solve ↗](https://www.geeksforgeeks.org/problems/candy/1) |  |

## Step 17: Binary Trees

_Traversals first, then combine answers from left and right subtrees._

| # | Problem | Level | LeetCode | GFG | Learn |
|---|---|---|---|---|---|
| 1 | Binary Tree Inorder Traversal | Easy | [Solve ↗](https://leetcode.com/problems/binary-tree-inorder-traversal/) | — | [📖 Learn](../dsa/11-trees/problems/01-binary-tree-traversals/) |
| 2 | Binary Tree Preorder Traversal | Easy | [Solve ↗](https://leetcode.com/problems/binary-tree-preorder-traversal/) | — | [📖 Learn](../FTP%20Plan/07-trees-bst/153-preorder-traversal/) |
| 3 | Binary Tree Postorder Traversal | Easy | [Solve ↗](https://leetcode.com/problems/binary-tree-postorder-traversal/) | — | [📖 Learn](../FTP%20Plan/07-trees-bst/154-postorder-traversal/) |
| 4 | Maximum Depth of Binary Tree | Easy | [Solve ↗](https://leetcode.com/problems/maximum-depth-of-binary-tree/) | [Solve ↗](https://www.geeksforgeeks.org/problems/height-of-binary-tree/1) | [📖 Learn](../dsa/11-trees/problems/02-maximum-depth/) |
| 5 | Balanced Binary Tree | Easy | [Solve ↗](https://leetcode.com/problems/balanced-binary-tree/) | — | [📖 Learn](../FTP%20Plan/07-trees-bst/162-check-if-tree-is-balanced/) |
| 6 | Diameter of Binary Tree | Easy | [Solve ↗](https://leetcode.com/problems/diameter-of-binary-tree/) | [Solve ↗](https://www.geeksforgeeks.org/problems/diameter-of-binary-tree/1) | [📖 Learn](../dsa/11-trees/problems/04-diameter-of-binary-tree/) |
| 7 | Same Tree | Easy | [Solve ↗](https://leetcode.com/problems/same-tree/) | — | [📖 Learn](../FTP%20Plan/07-trees-bst/157-check-if-two-trees-are-identical/) |
| 8 | Symmetric Tree | Easy | [Solve ↗](https://leetcode.com/problems/symmetric-tree/) | [Solve ↗](https://www.geeksforgeeks.org/problems/symmetric-tree/1) |  |
| 9 | Binary Tree Level Order Traversal | Medium | [Solve ↗](https://leetcode.com/problems/binary-tree-level-order-traversal/) | — | [📖 Learn](../dsa/11-trees/problems/05-level-order-traversal/) |
| 10 | Binary Tree Zigzag Level Order Traversal | Medium | [Solve ↗](https://leetcode.com/problems/binary-tree-zigzag-level-order-traversal/) | — | [📖 Learn](../FTP%20Plan/07-trees-bst/165-zigzag-level-order-traversal/) |
| 11 | Binary Tree Right Side View | Medium | [Solve ↗](https://leetcode.com/problems/binary-tree-right-side-view/) | — |  |
| 12 | Boundary Traversal of Binary Tree | Medium | — | [Solve ↗](https://www.geeksforgeeks.org/problems/boundary-traversal-of-binary-tree/1) | [📖 Learn](../FTP%20Plan/07-trees-bst/163-boundary-traversal/) |
| 13 | Top View of Binary Tree | Medium | — | [Solve ↗](https://www.geeksforgeeks.org/problems/top-view-of-binary-tree/1) | [📖 Learn](../FTP%20Plan/07-trees-bst/166-top-view-of-binary-tree/) |
| 14 | Bottom View of Binary Tree | Medium | — | [Solve ↗](https://www.geeksforgeeks.org/problems/bottom-view-of-binary-tree/1) | [📖 Learn](../FTP%20Plan/07-trees-bst/167-bottom-view-of-binary-tree/) |
| 15 | Lowest Common Ancestor of a Binary Tree | Medium | [Solve ↗](https://leetcode.com/problems/lowest-common-ancestor-of-a-binary-tree/) | — | [📖 Learn](../dsa/11-trees/problems/06-lowest-common-ancestor/) |
| 16 | Maximum Width of Binary Tree | Medium | [Solve ↗](https://leetcode.com/problems/maximum-width-of-binary-tree/) | — |  |
| 17 | All Nodes Distance K in Binary Tree | Medium | [Solve ↗](https://leetcode.com/problems/all-nodes-distance-k-in-binary-tree/) | — |  |
| 18 | Construct Binary Tree from Preorder and Inorder | Medium | [Solve ↗](https://leetcode.com/problems/construct-binary-tree-from-preorder-and-inorder-traversal/) | — | [📖 Learn](../FTP%20Plan/07-trees-bst/170-build-tree-from-inorder-and-preorder/) |
| 19 | Flatten Binary Tree to Linked List | Medium | [Solve ↗](https://leetcode.com/problems/flatten-binary-tree-to-linked-list/) | [Solve ↗](https://www.geeksforgeeks.org/problems/flatten-binary-tree-to-linked-list/1) |  |
| 20 | Vertical Order Traversal | Hard | [Solve ↗](https://leetcode.com/problems/vertical-order-traversal-of-a-binary-tree/) | — | [📖 Learn](../FTP%20Plan/07-trees-bst/164-vertical-order-traversal/) |
| 21 | Binary Tree Maximum Path Sum | Hard | [Solve ↗](https://leetcode.com/problems/binary-tree-maximum-path-sum/) | — | [📖 Learn](../FTP%20Plan/07-trees-bst/168-maximum-path-sum-in-binary-tree/) |
| 22 | Serialize and Deserialize Binary Tree | Hard | [Solve ↗](https://leetcode.com/problems/serialize-and-deserialize-binary-tree/) | — | [📖 Learn](../FTP%20Plan/07-trees-bst/169-serialize-and-deserialize-a-tree/) |

## Step 18: Binary Search Trees

_Use the ordering: smaller left, larger right._

| # | Problem | Level | LeetCode | GFG | Learn |
|---|---|---|---|---|---|
| 1 | Search in a Binary Search Tree | Easy | [Solve ↗](https://leetcode.com/problems/search-in-a-binary-search-tree/) | — |  |
| 2 | Two Sum IV: Input is a BST | Easy | [Solve ↗](https://leetcode.com/problems/two-sum-iv-input-is-a-bst/) | — |  |
| 3 | Insert into a Binary Search Tree | Medium | [Solve ↗](https://leetcode.com/problems/insert-into-a-binary-search-tree/) | — | [📖 Learn](../dsa/12-binary-search-tree/problems/01-insert-into-bst/) |
| 4 | Delete Node in a BST | Medium | [Solve ↗](https://leetcode.com/problems/delete-node-in-a-bst/) | — |  |
| 5 | Kth Smallest Element in a BST | Medium | [Solve ↗](https://leetcode.com/problems/kth-smallest-element-in-a-bst/) | — | [📖 Learn](../dsa/12-binary-search-tree/problems/03-kth-smallest-in-bst/) |
| 6 | Validate Binary Search Tree | Medium | [Solve ↗](https://leetcode.com/problems/validate-binary-search-tree/) | — | [📖 Learn](../dsa/12-binary-search-tree/problems/02-validate-bst/) |
| 7 | Lowest Common Ancestor of a BST | Medium | [Solve ↗](https://leetcode.com/problems/lowest-common-ancestor-of-a-binary-search-tree/) | — | [📖 Learn](../dsa/12-binary-search-tree/problems/04-lca-of-bst/) |
| 8 | Construct BST from Preorder Traversal | Medium | [Solve ↗](https://leetcode.com/problems/construct-binary-search-tree-from-preorder-traversal/) | — |  |
| 9 | Binary Search Tree Iterator | Medium | [Solve ↗](https://leetcode.com/problems/binary-search-tree-iterator/) | — |  |
| 10 | Recover Binary Search Tree | Medium | [Solve ↗](https://leetcode.com/problems/recover-binary-search-tree/) | — | [📖 Learn](../FTP%20Plan/07-trees-bst/175-recover-bst-with-swapped-nodes/) |

## Step 19: Graphs

_Model the problem as nodes and edges, then BFS, DFS, topological sort, shortest paths and MST._

| # | Problem | Level | LeetCode | GFG | Learn |
|---|---|---|---|---|---|
| 1 | BFS of Graph | Easy | — | [Solve ↗](https://www.geeksforgeeks.org/problems/bfs-traversal-of-graph/1) | [📖 Learn](../dsa/14-graphs/problems/01-bfs-traversal/) |
| 2 | DFS of Graph | Easy | — | [Solve ↗](https://www.geeksforgeeks.org/problems/depth-first-traversal-for-a-graph/1) | [📖 Learn](../dsa/14-graphs/problems/02-dfs-traversal/) |
| 3 | Flood Fill | Easy | [Solve ↗](https://leetcode.com/problems/flood-fill/) | — | [📖 Learn](../FTP%20Plan/08-graphs/182-flood-fill-algorithm/) |
| 4 | Number of Provinces | Medium | [Solve ↗](https://leetcode.com/problems/number-of-provinces/) | — | [📖 Learn](../FTP%20Plan/08-graphs/184-connected-components-in-graph/) |
| 5 | Number of Islands | Medium | [Solve ↗](https://leetcode.com/problems/number-of-islands/) | [Solve ↗](https://www.geeksforgeeks.org/problems/find-the-number-of-islands/1) | [📖 Learn](../dsa/14-graphs/problems/03-number-of-islands/) |
| 6 | Rotting Oranges | Medium | [Solve ↗](https://leetcode.com/problems/rotting-oranges/) | [Solve ↗](https://www.geeksforgeeks.org/problems/rotten-oranges2536/1) | [📖 Learn](../FTP%20Plan/08-graphs/183-rotten-oranges-problem/) |
| 7 | Detect Cycle in an Undirected Graph | Medium | — | [Solve ↗](https://www.geeksforgeeks.org/problems/detect-cycle-in-an-undirected-graph/1) | [📖 Learn](../FTP%20Plan/08-graphs/178-detect-cycle-in-undirected-graph/) |
| 8 | 01 Matrix | Medium | [Solve ↗](https://leetcode.com/problems/01-matrix/) | — |  |
| 9 | Surrounded Regions | Medium | [Solve ↗](https://leetcode.com/problems/surrounded-regions/) | — |  |
| 10 | Number of Enclaves | Medium | [Solve ↗](https://leetcode.com/problems/number-of-enclaves/) | — |  |
| 11 | Is Graph Bipartite? | Medium | [Solve ↗](https://leetcode.com/problems/is-graph-bipartite/) | — | [📖 Learn](../FTP%20Plan/08-graphs/193-bipartite-graph-check/) |
| 12 | Detect Cycle in a Directed Graph | Medium | — | [Solve ↗](https://www.geeksforgeeks.org/problems/detect-cycle-in-a-directed-graph/1) | [📖 Learn](../FTP%20Plan/08-graphs/179-detect-cycle-in-directed-graph/) |
| 13 | Topological Sort | Medium | — | [Solve ↗](https://www.geeksforgeeks.org/problems/topological-sort/1) | [📖 Learn](../FTP%20Plan/08-graphs/180-topological-sorting/) |
| 14 | Course Schedule | Medium | [Solve ↗](https://leetcode.com/problems/course-schedule/) | — | [📖 Learn](../dsa/14-graphs/problems/04-course-schedule/) |
| 15 | Course Schedule II | Medium | [Solve ↗](https://leetcode.com/problems/course-schedule-ii/) | — |  |
| 16 | Find Eventual Safe States | Medium | [Solve ↗](https://leetcode.com/problems/find-eventual-safe-states/) | — |  |
| 17 | Shortest Path in Undirected Graph (Unit Weights) | Medium | — | [Solve ↗](https://www.geeksforgeeks.org/problems/shortest-path-in-undirected-graph-having-unit-distance/1) |  |
| 18 | Dijkstra's Algorithm | Medium | — | [Solve ↗](https://www.geeksforgeeks.org/problems/implementing-dijkstra-set-1-adjacency-matrix/1) | [📖 Learn](../FTP%20Plan/08-graphs/186-dijkstras-algorithm/) |
| 19 | Network Delay Time | Medium | [Solve ↗](https://leetcode.com/problems/network-delay-time/) | [Solve ↗](https://www.geeksforgeeks.org/problems/network-delay-time/1) | [📖 Learn](../dsa/14-graphs/problems/05-network-delay-time/) |
| 20 | Cheapest Flights Within K Stops | Medium | [Solve ↗](https://leetcode.com/problems/cheapest-flights-within-k-stops/) | — |  |
| 21 | Path With Minimum Effort | Medium | [Solve ↗](https://leetcode.com/problems/path-with-minimum-effort/) | [Solve ↗](https://www.geeksforgeeks.org/problems/path-with-minimum-effort/1) |  |
| 22 | Bellman-Ford Algorithm | Medium | — | [Solve ↗](https://www.geeksforgeeks.org/problems/distance-from-the-source-bellman-ford-algorithm/1) | [📖 Learn](../FTP%20Plan/08-graphs/187-bellman-ford-algorithm/) |
| 23 | Floyd Warshall | Medium | — | [Solve ↗](https://www.geeksforgeeks.org/problems/implementing-floyd-warshall2042/1) | [📖 Learn](../FTP%20Plan/08-graphs/188-floyd-warshall-algorithm/) |
| 24 | Minimum Spanning Tree | Medium | — | [Solve ↗](https://www.geeksforgeeks.org/problems/minimum-spanning-tree/1) | [📖 Learn](../FTP%20Plan/08-graphs/190-kruskals-mst-algorithm/) |
| 25 | Number of Operations to Make Network Connected | Medium | [Solve ↗](https://leetcode.com/problems/number-of-operations-to-make-network-connected/) | — |  |
| 26 | Accounts Merge | Medium | [Solve ↗](https://leetcode.com/problems/accounts-merge/) | — |  |
| 27 | Alien Dictionary | Hard | — | [Solve ↗](https://www.geeksforgeeks.org/problems/alien-dictionary/1) |  |
| 28 | Word Ladder | Hard | [Solve ↗](https://leetcode.com/problems/word-ladder/) | — | [📖 Learn](../FTP%20Plan/08-graphs/194-word-ladder-problem/) |
| 29 | Critical Connections in a Network | Hard | [Solve ↗](https://leetcode.com/problems/critical-connections-in-a-network/) | — | [📖 Learn](../FTP%20Plan/08-graphs/197-articulation-points-and-bridges/) |
| 30 | Strongly Connected Components (Kosaraju) | Hard | — | [Solve ↗](https://www.geeksforgeeks.org/problems/strongly-connected-components-kosarajus-algo/1) | [📖 Learn](../FTP%20Plan/08-graphs/196-strongly-connected-components/) |

## Step 20: Dynamic Programming

_1D → grids → subsequences → strings → stocks → LIS → partitions._

| # | Problem | Level | LeetCode | GFG | Learn |
|---|---|---|---|---|---|
| 1 | Climbing Stairs | Easy | [Solve ↗](https://leetcode.com/problems/climbing-stairs/) | — | [📖 Learn](../dsa/15-dynamic-programming/problems/01-climbing-stairs/) |
| 2 | Frog Jump | Easy | — | [Solve ↗](https://www.geeksforgeeks.org/problems/geek-jump/1) |  |
| 3 | House Robber | Medium | [Solve ↗](https://leetcode.com/problems/house-robber/) | — | [📖 Learn](../dsa/15-dynamic-programming/problems/02-house-robber/) |
| 4 | House Robber II | Medium | [Solve ↗](https://leetcode.com/problems/house-robber-ii/) | — |  |
| 5 | Ninja's Training | Medium | — | [Solve ↗](https://www.geeksforgeeks.org/problems/geeks-training/1) | [📖 Learn](../FTP%20Plan/09-dynamic-programming/224-ninja-training-problem/) |
| 6 | Unique Paths | Medium | [Solve ↗](https://leetcode.com/problems/unique-paths/) | — | [📖 Learn](../FTP%20Plan/09-dynamic-programming/222-unique-paths/) |
| 7 | Unique Paths II | Medium | [Solve ↗](https://leetcode.com/problems/unique-paths-ii/) | — |  |
| 8 | Minimum Path Sum | Medium | [Solve ↗](https://leetcode.com/problems/minimum-path-sum/) | — | [📖 Learn](../FTP%20Plan/09-dynamic-programming/223-minimum-path-sum/) |
| 9 | Triangle | Medium | [Solve ↗](https://leetcode.com/problems/triangle/) | — |  |
| 10 | Subset Sum Problem | Medium | — | [Solve ↗](https://www.geeksforgeeks.org/problems/subset-sum-problem-1611555638/1) | [📖 Learn](../FTP%20Plan/09-dynamic-programming/206-subset-sum-problem/) |
| 11 | Partition Equal Subset Sum | Medium | [Solve ↗](https://leetcode.com/problems/partition-equal-subset-sum/) | — | [📖 Learn](../FTP%20Plan/09-dynamic-programming/207-partition-equal-subset-sum/) |
| 12 | 0/1 Knapsack | Medium | — | [Solve ↗](https://www.geeksforgeeks.org/problems/0-1-knapsack-problem0945/1) | [📖 Learn](../dsa/15-dynamic-programming/problems/05-zero-one-knapsack/) |
| 13 | Coin Change | Medium | [Solve ↗](https://leetcode.com/problems/coin-change/) | — | [📖 Learn](../dsa/15-dynamic-programming/problems/03-coin-change/) |
| 14 | Coin Change II | Medium | [Solve ↗](https://leetcode.com/problems/coin-change-ii/) | — | [📖 Learn](../FTP%20Plan/09-dynamic-programming/203-coin-change-problem/) |
| 15 | Target Sum | Medium | [Solve ↗](https://leetcode.com/problems/target-sum/) | — |  |
| 16 | Rod Cutting | Medium | — | [Solve ↗](https://www.geeksforgeeks.org/problems/rod-cutting0840/1) | [📖 Learn](../FTP%20Plan/09-dynamic-programming/216-rod-cutting-problem/) |
| 17 | Longest Common Subsequence | Medium | [Solve ↗](https://leetcode.com/problems/longest-common-subsequence/) | [Solve ↗](https://www.geeksforgeeks.org/problems/longest-common-subsequence/1) | [📖 Learn](../dsa/15-dynamic-programming/problems/04-longest-common-subsequence/) |
| 18 | Longest Palindromic Subsequence | Medium | [Solve ↗](https://leetcode.com/problems/longest-palindromic-subsequence/) | [Solve ↗](https://www.geeksforgeeks.org/problems/longest-palindromic-subsequence/1) | [📖 Learn](../FTP%20Plan/09-dynamic-programming/211-longest-palindromic-subsequence/) |
| 19 | Edit Distance | Medium | [Solve ↗](https://leetcode.com/problems/edit-distance/) | [Solve ↗](https://www.geeksforgeeks.org/problems/edit-distance/1) | [📖 Learn](../FTP%20Plan/09-dynamic-programming/212-edit-distance/) |
| 20 | Best Time to Buy and Sell Stock II | Medium | [Solve ↗](https://leetcode.com/problems/best-time-to-buy-and-sell-stock-ii/) | — |  |
| 21 | Best Time to Buy and Sell Stock with Cooldown | Medium | [Solve ↗](https://leetcode.com/problems/best-time-to-buy-and-sell-stock-with-cooldown/) | — |  |
| 22 | Longest Increasing Subsequence | Medium | [Solve ↗](https://leetcode.com/problems/longest-increasing-subsequence/) | [Solve ↗](https://www.geeksforgeeks.org/problems/longest-increasing-subsequence/1) | [📖 Learn](../dsa/15-dynamic-programming/problems/06-longest-increasing-subsequence/) |
| 23 | Largest Divisible Subset | Medium | [Solve ↗](https://leetcode.com/problems/largest-divisible-subset/) | — |  |
| 24 | Word Break | Medium | [Solve ↗](https://leetcode.com/problems/word-break/) | [Solve ↗](https://www.geeksforgeeks.org/problems/word-break/1) | [📖 Learn](../FTP%20Plan/09-dynamic-programming/225-word-break-problem/) |
| 25 | Count Square Submatrices with All Ones | Medium | [Solve ↗](https://leetcode.com/problems/count-square-submatrices-with-all-ones/) | [Solve ↗](https://www.geeksforgeeks.org/problems/count-square-submatrices-with-all-ones/1) |  |
| 26 | Distinct Subsequences | Hard | [Solve ↗](https://leetcode.com/problems/distinct-subsequences/) | — |  |
| 27 | Wildcard Matching | Hard | [Solve ↗](https://leetcode.com/problems/wildcard-matching/) | — | [📖 Learn](../FTP%20Plan/02-strings/065-wildcard-matching/) |
| 28 | Best Time to Buy and Sell Stock III | Hard | [Solve ↗](https://leetcode.com/problems/best-time-to-buy-and-sell-stock-iii/) | — |  |
| 29 | Matrix Chain Multiplication | Hard | — | [Solve ↗](https://www.geeksforgeeks.org/problems/matrix-chain-multiplication0303/1) | [📖 Learn](../FTP%20Plan/09-dynamic-programming/213-matrix-chain-multiplication/) |
| 30 | Palindrome Partitioning II | Hard | [Solve ↗](https://leetcode.com/problems/palindrome-partitioning-ii/) | — | [📖 Learn](../FTP%20Plan/09-dynamic-programming/215-palindrome-partitioning/) |
| 31 | Burst Balloons | Hard | [Solve ↗](https://leetcode.com/problems/burst-balloons/) | — |  |
| 32 | Maximal Rectangle | Hard | [Solve ↗](https://leetcode.com/problems/maximal-rectangle/) | — |  |

## Step 21: Tries

_Prefix trees for words and bits._

| # | Problem | Level | LeetCode | GFG | Learn |
|---|---|---|---|---|---|
| 1 | Implement Trie (Prefix Tree) | Medium | [Solve ↗](https://leetcode.com/problems/implement-trie-prefix-tree/) | — | [📖 Learn](../dsa/17-tries/problems/01-implement-trie/) |
| 2 | Longest Word in Dictionary | Medium | [Solve ↗](https://leetcode.com/problems/longest-word-in-dictionary/) | — | [📖 Learn](../dsa/17-tries/problems/02-longest-word-in-dictionary/) |
| 3 | Replace Words | Medium | [Solve ↗](https://leetcode.com/problems/replace-words/) | — | [📖 Learn](../dsa/17-tries/problems/03-replace-words/) |
| 4 | Maximum XOR of Two Numbers in an Array | Medium | [Solve ↗](https://leetcode.com/problems/maximum-xor-of-two-numbers-in-an-array/) | [Solve ↗](https://www.geeksforgeeks.org/problems/maximum-xor-of-two-numbers-in-an-array/1) |  |
| 5 | Count of Distinct Substrings | Hard | — | [Solve ↗](https://www.geeksforgeeks.org/problems/count-of-distinct-substrings/1) | [📖 Learn](../FTP%20Plan/02-strings/069-count-distinct-substrings/) |
| 6 | Word Search II | Hard | [Solve ↗](https://leetcode.com/problems/word-search-ii/) | — |  |
