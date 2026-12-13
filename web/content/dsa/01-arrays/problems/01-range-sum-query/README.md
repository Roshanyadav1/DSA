---
title: Range Sum Query - Immutable
slug: range-sum-query
difficulty: Easy
order: 1
patterns: [array, prefix-sum, design]
companies: [Amazon, Meta, Google, Palantir]
leetcode: https://leetcode.com/problems/range-sum-query-immutable/
visualizer: prefix-sum
---

## Problem

Design a class `NumArray` that is constructed from an integer array `nums` and supports many calls
of `sumRange(left, right)`, which returns `nums[left] + nums[left+1] + … + nums[right]`
(inclusive). The array never changes after construction.

## Examples

```text
Input:  nums = [-2, 0, 3, -5, 2, -1]
        sumRange(0, 2), sumRange(2, 5), sumRange(0, 5)
Output: 1, -1, -3
Explanation: -2+0+3 = 1;  3-5+2-1 = -1;  sum of all = -3
```

```text
Input:  nums = [5]
        sumRange(0, 0)
Output: 5
```

## Constraints

- `1 ≤ nums.length ≤ 10⁴`
- `-10⁵ ≤ nums[i] ≤ 10⁵`
- `0 ≤ left ≤ right < nums.length`
- At most `10⁴` calls to `sumRange`.

## Intuition

Clue: **many queries on an array that never changes**. Re-adding the same elements for every
query is wasteful — precompute once, answer fast.

If `pre[i]` = sum of the first `i` elements, then the sum of `nums[l..r]` is "everything up to r"
minus "everything before l":

```
 index :      0    1    2    3    4    5
 nums  :     -2    0    3   -5    2   -1
 pre   :  0  -2   -2    1   -4   -2   -3
          ^pre[0]                      ^pre[6]

 sumRange(2, 5) = pre[6] - pre[2] = -3 - (-2) = -1
                  |<---- all of 0..5 ---->|
                  |<-0..1->|  subtract
```

Using a size `n + 1` array with `pre[0] = 0` removes the special case for `left = 0`.

## Approach 1: Brute Force

Loop from `left` to `right` per query. O(n) per query, O(q · n) total = 10⁸ in the worst case —
borderline, and terrible if queries grow.

## Approach 2: Optimal

1. Constructor: allocate `pre` of size `n + 1`, `pre[0] = 0`.
2. For `i = 0..n-1`: `pre[i+1] = pre[i] + nums[i]`.
3. `sumRange(l, r)` returns `pre[r+1] - pre[l]`.

## Dry Run

Building `pre` for `nums = [-2, 0, 3, -5, 2, -1]`:

| i | nums[i] | pre[i] | pre[i+1] = pre[i] + nums[i] |
|---|---|---|---|
| 0 | -2 | 0 | -2 |
| 1 | 0 | -2 | -2 |
| 2 | 3 | -2 | 1 |
| 3 | -5 | 1 | -4 |
| 4 | 2 | -4 | -2 |
| 5 | -1 | -2 | -3 |

Queries:

| Query | Formula | Result |
|---|---|---|
| sumRange(0, 2) | pre[3] − pre[0] = 1 − 0 | **1** |
| sumRange(2, 5) | pre[6] − pre[2] = −3 − (−2) | **-1** |
| sumRange(0, 5) | pre[6] − pre[0] = −3 − 0 | **-3** |

## Complexity

- **Time:** O(n) preprocessing, **O(1)** per query.
- **Space:** O(n) for the prefix array.

## Edge Cases

- `left == right` → single element, formula still works.
- `left == 0` → `pre[0] = 0` handles it without branching.
- Large sums → use `long long` if `n · max|nums[i]|` may exceed 2·10⁹ (here 10⁹, fine, but be safe).

## Follow-ups & Interview Tips

- **Array is mutable** (Range Sum Query – Mutable) → prefix sums need O(n) per update; use a
  **Fenwick tree / segment tree** for O(log n) updates and queries.
- **2D version** (Range Sum Query 2D) → `pre[r+1][c+1] = a[r][c] + pre[r][c+1] + pre[r+1][c] − pre[r][c]`
  and inclusion–exclusion for queries.
- Prefix sums + hash map count **subarrays with sum K** — see the Hashing topic.
- Mention the trade-off: O(n) extra memory buys O(1) queries.

## Related Problems

- [Range Sum Query 2D - Immutable](https://leetcode.com/problems/range-sum-query-2d-immutable/)
- [Range Sum Query - Mutable](https://leetcode.com/problems/range-sum-query-mutable/)
- [Find Pivot Index](https://leetcode.com/problems/find-pivot-index/)
- [Subarray Sum Equals K](../../../03-hashing/problems/05-subarray-sum-equals-k/)
