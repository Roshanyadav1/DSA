---
title: "Search in infinite sorted array"
number: 149
slug: 149-search-in-infinite-sorted-array
level: Core
difficulty: Medium
patterns: [binary-search, exponential-search]
link: https://leetcode.com/problems/search-in-a-sorted-array-of-unknown-size/
---

## Problem

You are given a sorted array of **unknown (or infinite) size**. You cannot call `size()`; you can
only read `get(i)`, which returns the value at `i`, or `INT_MAX` if `i` is past the end. Find the
index of `target`, or return `-1`.

- Input: a reader `get(i)` over a sorted array, `int target`
- Output: index or `-1`, in O(log p), where p is the target's position

## Example

```text
Input:  arr = [3,5,7,9,10,90,100,130,140,160,170], target = 10
Output: 4

Input:  same array, target = 11
Output: -1
```

## Approach

Binary search needs an upper bound `hi` with `get(hi) >= target`. Find one by **doubling**:
check index 1, 2, 4, 8, … until the value is at least the target. That takes O(log p) steps, and
the final window `[hi/2, hi]` has size at most p, so the binary search inside it is also O(log p).
This is called **exponential search**.
Brute force: a linear scan from 0 until the value is ≥ target, O(p).

1. `lo = 0, hi = 1`.
2. While `get(hi) < target`: `lo = hi + 1`, `hi *= 2`.
3. Standard binary search on `[lo, hi]`. Out-of-range reads return `INT_MAX`, which compares as "too big", so they are safe.

## Dry Run

`target = 10`

| phase | lo | hi | get(hi) / get(mid) | action |
|-------|----|----|--------------------|--------|
| expand | 0 | 1 | 5 < 10 | lo = 2, hi = 2 |
| expand | 2 | 2 | 7 < 10 | lo = 3, hi = 4 |
| expand | 3 | 4 | 10 ≥ 10 | stop expanding |
| search | 3 | 4 | mid = 3, value 9 < 10 | lo = 4 |
| search | 4 | 4 | mid = 4, value 10 | return **4** |

## Complexity

- **Time:** O(log p). log p doubling steps plus a binary search over a window of size ≤ p.
- **Space:** O(1).

## Edge Cases

- Target at index 0 or 1 (the first check already covers it).
- Target bigger than every element: `hi` keeps doubling into the `INT_MAX` region, which stops the expansion. Then binary search returns -1.
- Target smaller than the first element.
- `hi` overflow on truly huge arrays: use `long long` indices.

## Tips & Tricks

- "Unknown size", "infinite", "stream", "can't call length" means exponential search (double, then binary search).
- Moving `lo` to `hi + 1` while doubling keeps the final window small (optional, but neat).
- Sentinel reads (`INT_MAX` past the end) let you treat the array as infinite with no special cases.
- Mistake: doubling with `hi = hi * 2` from `hi = 0`, which never grows. Start at 1.

## Interview Follow-ups

- Find the first 1 in an infinite sorted binary array (exponential search + lower bound).
- Why double rather than triple? Any constant factor works and still gives O(log p).
- Unbounded binary search for the first x where a monotonic f(x) > 0.
- Search a sorted linked list (no random access, so binary search doesn't help; use a skip list).
