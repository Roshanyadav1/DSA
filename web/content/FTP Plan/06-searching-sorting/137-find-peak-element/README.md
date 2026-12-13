---
title: "Find peak element"
number: 137
slug: 137-find-peak-element
level: Core
related: dsa/07-binary-search/problems/04-find-peak-element
difficulty: Medium
patterns: [binary-search]
link: https://leetcode.com/problems/find-peak-element/
---

> 📖 Full deep-dive with more approaches: [Find Peak Element](../../../dsa/07-binary-search/problems/04-find-peak-element/)

## Problem

A **peak** is an element strictly greater than its neighbours. Given `nums` where
`nums[i] != nums[i+1]`, return the index of **any** peak. Treat `nums[-1] = nums[n] = −∞`, so the
ends can be peaks. The algorithm must be **O(log n)**.

## Example

```text
Input:  nums = [1,2,3,1]
Output: 2

Input:  nums = [1,2,1,3,5,6,4]
Output: 5        (index 1 is also a valid answer)
```

## Approach

Look at `nums[mid]` and `nums[mid+1]`. If you are going **uphill** (`nums[mid] < nums[mid+1]`),
keep climbing right: the values either keep rising until the end (and the end is a peak because
`nums[n] = −∞`) or they drop somewhere, and that drop point is a peak. So a peak is guaranteed on
the right. If you are going downhill, by the same logic a peak exists at `mid` or to its left.
The array does not need to be sorted, only the *slope* is used.
Brute force: a linear scan for the first `i` with `nums[i] > nums[i+1]`, O(n).

1. `lo = 0, hi = n - 1`. While `lo < hi`:
2. `mid = lo + (hi - lo)/2`.
3. If `nums[mid] < nums[mid+1]`, set `lo = mid + 1` (peak is strictly right).
4. Else `hi = mid` (mid itself might be the peak).
5. When `lo == hi`, that index is a peak.

## Dry Run

`nums = [1,2,1,3,5,6,4]`

| lo | hi | mid | nums[mid] vs nums[mid+1] | action |
|----|----|-----|--------------------------|--------|
| 0 | 6 | 3 | 3 < 5 (uphill) | lo = 4 |
| 4 | 6 | 5 | 6 > 4 (downhill) | hi = 5 |
| 4 | 5 | 4 | 5 < 6 (uphill) | lo = 5 |

`lo == hi == 5`, so the answer is **5**.

## Complexity

- **Time:** O(log n).
- **Space:** O(1).

## Edge Cases

- Single element: index 0.
- Strictly increasing array: the last index. Strictly decreasing: index 0.
- `mid + 1` is always valid because `lo < hi` implies `mid < hi`.

## Tips & Tricks

- Binary search works on **any monotonic decision**, not only on sorted data.
- Use `lo < hi` with `hi = mid`. Never `hi = mid - 1` here, or you can skip the peak.
- Recognize it: "any peak", "local maximum", "bitonic", "mountain".
- Mistake: also comparing with `nums[mid-1]`. That is unnecessary and creates boundary bugs.

## Interview Follow-ups

- Peak Index in a Mountain Array (LeetCode 852), where there is exactly one peak.
- Find a peak in a 2D grid (LeetCode 1901): binary search on columns, O(m log n).
- Equal neighbours allowed: the worst case becomes O(n).
- Search for a target in a bitonic array: find the peak, then binary search both sides.
