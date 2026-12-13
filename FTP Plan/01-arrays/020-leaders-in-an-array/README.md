---
title: "Leaders in an array"
number: 20
slug: 020-leaders-in-an-array
level: Intermediate
difficulty: Easy
patterns: [suffix-max, right-to-left-scan]
link: https://www.geeksforgeeks.org/problems/leaders-in-an-array-1587115620/1
---

## Problem

An element is a **leader** if it is greater than or equal to every element to its right. The last
element is always a leader. Given an array `arr`, return all leaders in their original
left-to-right order.

- Input: `arr`
- Output: the list of leaders

## Example

```text
Input:  arr = [16, 17, 4, 3, 5, 2]
Output: [17, 5, 2]

Input:  arr = [10, 4, 2, 4, 1]
Output: [10, 4, 4, 1]     (ties count: 4 >= 4)
```

## Approach

Brute force: for each element, scan everything to its right. That is O(n²).

Intuition: "greater than everything to my right" only depends on the **maximum** to the right. Scan
from right to left and keep `maxRight`, the largest value seen so far. An element is a leader exactly
when it is `>= maxRight`. Leaders are found in reverse, so reverse the list at the end.

1. `maxRight = -infinity`, `leaders = []`.
2. For `i = n-1` down to `0`: if `arr[i] >= maxRight`, append `arr[i]` and set `maxRight = arr[i]`.
3. Reverse `leaders` and return it.

## Dry Run

`arr = [16, 17, 4, 3, 5, 2]`

| i | arr[i] | maxRight before | leader? | maxRight after | leaders (reversed) |
|---|---|---|---|---|---|
| 5 | 2 | -inf | yes | 2 | [2] |
| 4 | 5 | 2 | yes | 5 | [2,5] |
| 3 | 3 | 5 | no | 5 | [2,5] |
| 2 | 4 | 5 | no | 5 | [2,5] |
| 1 | 17 | 5 | yes | 17 | [2,5,17] |
| 0 | 16 | 17 | no | 17 | [2,5,17] |

Reverse to get **[17, 5, 2]**.

## Complexity

- Time: **O(n)**, one right-to-left pass plus a reverse.
- Space: **O(1)** extra, besides the output list.

## Edge Cases

- Single element: it is a leader.
- Strictly decreasing array: every element is a leader.
- Strictly increasing array: only the last element.
- Duplicates: check whether the problem says `>=` or `>`. This version uses `>=` (GFG); with `>`, the second `4` in `[10,4,2,4,1]` would not count.

## Tips & Tricks

- Signal: "compared with all elements to the right/left" calls for a **running suffix/prefix max**.
- Memory hook: "walk from the right, carrying the tallest so far."
- Scanning left to right is the trap that leads to O(n²) or a stack you don't need.
- Common mistake: forgetting to reverse, which outputs leaders right-to-left.

## Interview Follow-ups

- Replace every element with the greatest element to its right (LeetCode 1299).
- Next greater element for each index (monotonic stack).
- Count the buildings that can see the sunset (the same idea).
