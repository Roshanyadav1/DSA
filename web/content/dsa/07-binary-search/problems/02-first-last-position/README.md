---
title: Find First and Last Position of Element in Sorted Array
slug: first-last-position
difficulty: Medium
order: 2
patterns: [binary-search, lower-bound, array]
companies: [Meta, Amazon, Google, Microsoft, LinkedIn]
leetcode: https://leetcode.com/problems/find-first-and-last-position-of-element-in-sorted-array/
---

## Problem

Given an array `nums` sorted in non-decreasing order (duplicates allowed) and a `target`, return
`[first, last]` — the first and last indices where `target` appears. If it doesn't appear, return
`[-1, -1]`. Must run in **O(log n)**.

## Examples

```text
Input:  nums = [5,7,7,8,8,10], target = 8
Output: [3,4]
Explanation: 8 occupies indices 3 and 4.
```

```text
Input:  nums = [5,7,7,8,8,10], target = 6
Output: [-1,-1]
```

```text
Input:  nums = [], target = 0
Output: [-1,-1]
```

## Constraints

- `0 <= nums.length <= 10^5`
- `-10^9 <= nums[i], target <= 10^9`
- `nums` is non-decreasing.

## Intuition

Finding *an* 8 with normal binary search and then walking left/right is O(n) when the array is
all 8s. Instead, ask two **monotonic yes/no questions**:

```text
index:          0  1  2  3  4  5
nums:           5  7  7  8  8  10
nums[i] >= 8:   F  F  F  T  T  T     first T = 3  → first position
nums[i] >  8:   F  F  F  F  F  T     first T = 5  → last position = 5 − 1 = 4
```

Both are "find the first true" → the **lower-bound** template, run twice.

## Approach 1: Brute Force

Scan left to right; record the first and last index where `nums[i] == target`.

- Time: **O(n)**.
- Space: **O(1)**.

## Approach 2: Optimal

Write one helper `lowerBound(x)` = first index `i` with `nums[i] >= x` (returns `n` if none):

1. `lo = 0`, `hi = n` (n is a valid answer: "none").
2. While `lo < hi`: `mid = lo + (hi−lo)/2`; if `nums[mid] >= x` → `hi = mid`, else `lo = mid + 1`.
3. Return `lo`.

Then:
1. `first = lowerBound(target)`. If `first == n` or `nums[first] != target` → `[-1,-1]`.
2. `last = lowerBound(target + 1) − 1` (first element `> target`, minus one). Use `long long` for
   `target + 1` to avoid overflow at `INT_MAX` — or write a separate `upperBound` with `>`.
3. Return `[first, last]`.

## Dry Run

`nums = [5,7,7,8,8,10]`, `n = 6`

**lowerBound(8)** (first `>= 8`):

| lo | hi | mid | nums[mid] | >= 8? | update |
|---|---|---|---|---|---|
| 0 | 6 | 3 | 8 | yes | hi = 3 |
| 0 | 3 | 1 | 7 | no | lo = 2 |
| 2 | 3 | 2 | 7 | no | lo = 3 |
| 3 | 3 | – | – | stop | first = **3** |

**upperBound(8)** (first `> 8`):

| lo | hi | mid | nums[mid] | > 8? | update |
|---|---|---|---|---|---|
| 0 | 6 | 3 | 8 | no | lo = 4 |
| 4 | 6 | 5 | 10 | yes | hi = 5 |
| 4 | 5 | 4 | 8 | no | lo = 5 |
| 5 | 5 | – | – | stop | 5 → last = **4** |

Answer: **[3, 4]**.

## Complexity

- **Time: O(log n)** — two binary searches.
- **Space: O(1)**.

## Edge Cases

- Empty array → `[-1,-1]` (lowerBound returns 0 == n).
- Target smaller than all / larger than all elements.
- All elements equal to target → `[0, n−1]`.
- Single occurrence → `first == last`.

## Follow-ups & Interview Tips

- In C++ you can use `lower_bound(nums.begin(), nums.end(), t)` and `upper_bound(...)`; but be ready to
  implement them by hand — that's usually the point of the question.
- *Count of target?* `upperBound − lowerBound`.
- Explain why the `lo < hi` + `hi = mid` template never loops forever (mid rounds down, so `lo = mid + 1`
  or `hi = mid` always shrinks the range).

## Related Problems

- [Binary Search](../01-binary-search/)
- [Search Insert Position](https://leetcode.com/problems/search-insert-position/)
- [First Bad Version](https://leetcode.com/problems/first-bad-version/)
- [Count occurrences of a number in a sorted array (GFG)](https://www.geeksforgeeks.org/problems/number-of-occurrence2259/1)
