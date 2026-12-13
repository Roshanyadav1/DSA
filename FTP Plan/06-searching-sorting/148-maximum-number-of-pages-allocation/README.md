---
title: "Maximum number of pages allocation"
number: 148
slug: 148-maximum-number-of-pages-allocation
level: Core
difficulty: Hard
patterns: [binary-search-on-answer, greedy]
link: https://leetcode.com/problems/divide-chocolate/
---

## Problem

This is the "maximize the minimum" twin of Book Allocation (#139). `arr[i]` is the number of
pages in book `i`. Split the books into exactly `k` **contiguous** non-empty groups, one per
student, so that the **minimum** number of pages any student receives is as **large** as possible.
Return that value. Assume `1 ≤ k ≤ n`.

- Input: `vector<int> arr`, `int k`
- Output: the maximum possible value of the smallest group sum

## Example

```text
Input:  arr = [12,34,67,90], k = 2
Output: 90       ([12,34,67] | [90] -> min(113, 90))

Input:  arr = [1,2,3,4,5,6,7,8,9], k = 6
Output: 6        ([1,2,3] [4,5] [6] [7] [8] [9])
```

## Approach

Guess a target `x`: *can every student get at least `x` pages?* Walk the books greedily and close
a group as soon as its sum reaches `x`. Closing early leaves as many pages as possible for later
groups. If you form **≥ k** groups, the answer is yes, because leftover groups can be merged into
the last one without lowering any sum below `x`. A smaller `x` is always easier, so binary search
for the **largest feasible x**.
Brute force: try all C(n−1, k−1) cut positions, which is exponential.

1. `lo = 1`, `hi = sum / k` (the minimum can never exceed the average).
2. `groups(x)`: running sum; when `sum >= x`, count a group and reset the sum.
3. If `groups(mid) >= k`: `ans = mid`, `lo = mid + 1`; else `hi = mid - 1`.

## Dry Run

`arr = [12,34,67,90]`, `k = 2`, lo = 1, hi = 203 / 2 = 101

| lo | hi | mid (x) | greedy groups | count | action |
|----|----|---------|---------------|-------|--------|
| 1 | 101 | 51 | [12,34,67] [90] | 2 | ans = 51, lo = 52 |
| 52 | 101 | 76 | [12,34,67] [90] | 2 | ans = 76, lo = 77 |
| 77 | 101 | 89 | [12,34,67] [90] | 2 | ans = 89, lo = 90 |
| 90 | 101 | 95 | [12,34,67] (90 < 95) | 1 | hi = 94 |
| 90 | 94 | 92 | [12,34,67] | 1 | hi = 91 |
| 90 | 91 | 90 | [12,34,67] [90] | 2 | ans = 90, lo = 91 |
| 91 | 91 | 91 | [12,34,67] | 1 | hi = 90 (stop) |

Answer: **90**.

## Complexity

- **Time:** O(n log(sum / k)).
- **Space:** O(1).

## Edge Cases

- `k == 1`: the answer is `sum(arr)`. `k == n`: the answer is `min(arr)`.
- A trailing partial group (sum < x) is merged into the previous group, so do not count it.
- Large sums: use `long long`.

## Tips & Tricks

- Mirror image of #139: there you **minimize the max** (smallest feasible cap, count ≤ k). Here you **maximize the min** (largest feasible x, count ≥ k).
- The greedy closes a group as soon as it reaches `x`. In #139 a group is closed just before it would exceed the cap.
- When maximizing, move `lo` up on success. When minimizing, move `hi` down on success.
- Mistake: requiring *exactly* k groups in the check. "≥ k" is correct because extra groups can be merged.

## Interview Follow-ups

- Divide Chocolate (LeetCode 1231): k cuts give k + 1 pieces, and you keep the smallest piece.
- Aggressive Cows (#138), the same "maximize the minimum" idea applied to distances.
- Return the actual cut positions.
- Circular arrangement of books.
