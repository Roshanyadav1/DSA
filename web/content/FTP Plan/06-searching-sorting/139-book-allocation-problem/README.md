---
title: "Book allocation problem"
number: 139
slug: 139-book-allocation-problem
level: Core
difficulty: Medium
patterns: [binary-search-on-answer, greedy]
link: https://www.geeksforgeeks.org/problems/allocate-minimum-number-of-pages0937/1
---

## Problem

`arr[i]` is the number of pages in book `i`. Allocate the books to `k` students so that:
each student gets at least one book, each book goes to exactly one student, and each student
gets a **contiguous** block of books. **Minimize the maximum** number of pages any student gets.
Return `-1` if `k > n`.

- Input: `vector<int> arr`, `int k`
- Output: the minimum possible value of the maximum pages for one student

## Example

```text
Input:  arr = [12,34,67,90], k = 2
Output: 113      ([12,34,67] | [90] -> max(113, 90))

Input:  arr = [15,17,20], k = 5
Output: -1       (more students than books)
```

## Approach

Ask the yes/no question: *if no student may read more than `cap` pages, how many students do we
need?* Fill each student greedily until the next book would exceed `cap`. A bigger `cap` never
needs more students, so feasibility is monotonic. Binary search for the **smallest cap** that needs
≤ k students.
Brute force: try every possible split (or every cap value), which is exponential or O(n · sum).

1. If `k > n`, return -1.
2. `lo = max(arr)` (someone must hold the biggest book), `hi = sum(arr)` (one student holds everything).
3. `studentsNeeded(cap)`: walk the books, start a new student whenever `current + book > cap`.
4. If `studentsNeeded(mid) <= k`: record `ans = mid` and set `hi = mid - 1`. Else `lo = mid + 1`.

## Dry Run

`arr = [12,34,67,90]`, `k = 2`, lo = 90, hi = 203

| lo | hi | mid (cap) | groups | students | action |
|----|----|-----------|--------|----------|--------|
| 90 | 203 | 146 | [113] [90] | 2 | ans = 146, hi = 145 |
| 90 | 145 | 117 | [113] [90] | 2 | ans = 117, hi = 116 |
| 90 | 116 | 103 | [46] [67] [90] | 3 | lo = 104 |
| 104 | 116 | 110 | [46] [67] [90] | 3 | lo = 111 |
| 111 | 116 | 113 | [113] [90] | 2 | ans = 113, hi = 112 |
| 111 | 112 | 111, then 112 | 3 groups each | 3 | lo = 113 (stop) |

Answer: **113**.

## Complexity

- **Time:** O(n log(sum)). An O(n) greedy check per binary-search step.
- **Space:** O(1).

## Edge Cases

- `k > n`: impossible, return -1.
- `k == n`: the answer is `max(arr)`. `k == 1`: the answer is `sum(arr)`.
- Starting `lo` at `max(arr)` guarantees no single book exceeds the cap.
- Large page counts: keep the sum in `long long`.

## Tips & Tricks

- Same template as Painter's Partition (#140) and Split Array Largest Sum (LeetCode 410). Learn it once.
- "Contiguous" + "minimize the maximum" means binary search on the answer + greedy count.
- Using fewer than k students is fine: you can always split a group further, because k ≤ n.
- Mistake: `lo = 0` or `lo = min(arr)`. The check then needs an extra "book > cap" guard.

## Interview Follow-ups

- Also return the actual allocation (re-run the greedy at the final cap).
- Non-contiguous allocation: this becomes multiway number partitioning (NP-hard).
- Maximize the *minimum* pages instead (#148).
- Capacity to Ship Packages Within D Days (LeetCode 1011).
