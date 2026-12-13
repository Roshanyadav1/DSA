---
title: "Range sum query (Prefix/Suffix)"
number: 36
slug: 036-range-sum-query
level: Advanced
visualizer: prefix-sum
related: dsa/01-arrays/problems/01-range-sum-query
difficulty: Easy
patterns: [prefix-sum, design]
link: https://leetcode.com/problems/range-sum-query-immutable/
---

> 📖 Full deep-dive with more approaches: [Range Sum Query - Immutable](../../../dsa/01-arrays/problems/01-range-sum-query/)

## Problem

Given a fixed array `nums`, answer many queries `sumRange(l, r)` = `nums[l] + … + nums[r]`
(inclusive) quickly. The array never changes after construction.

## Example

```text
Input:  nums = [-2, 0, 3, -5, 2, -1]
        sumRange(0, 2), sumRange(2, 5), sumRange(0, 5)
Output: 1, -1, -3
```

## Approach

**Brute force:** loop from `l` to `r` per query, O(n) each.

**Intuition:** precompute running totals once. `pre[i]` = sum of the first `i` elements, so the sum
of `[l, r]` is "everything up to r" minus "everything before l". A **suffix** array works the same way
from the right: `suf[i]` = sum of `nums[i..n−1]`, and `sum(l, r) = suf[l] − suf[r+1]`.

1. `pre[0] = 0`, `pre[i+1] = pre[i] + nums[i]` (size `n + 1` avoids an `l == 0` special case).
2. `suf[n] = 0`, `suf[i] = suf[i+1] + nums[i]`.
3. `sumRange(l, r) = pre[r+1] − pre[l]` (or `suf[l] − suf[r+1]`).

## Dry Run

| i | 0 | 1 | 2 | 3 | 4 | 5 | 6 |
|---|---|---|---|---|---|---|---|
| nums[i] | -2 | 0 | 3 | -5 | 2 | -1 | |
| pre[i] | 0 | -2 | -2 | 1 | -4 | -2 | -3 |
| suf[i] | -3 | -1 | -1 | -4 | 1 | -1 | 0 |

`sumRange(2, 5) = pre[6] − pre[2] = −3 − (−2) = −1`, and `suf[2] − suf[6] = −1 − 0 = −1`.

## Complexity

- **Time:** O(n) to build, O(1) per query.
- **Space:** O(n) for each helper array.

## Edge Cases

- `l == r`: a single element, still `pre[r+1] − pre[l]`.
- `l == 0`: `pre[0] = 0` handles it with no branch.
- Large values / many elements: store sums in `long long`.

## Tips & Tricks

- "Many range-sum queries on a static array" → **prefix sums**.
- Use size `n + 1` with a leading 0; it removes off-by-one branches.
- Suffix sums are the mirror image; useful when the problem talks about "sum of the rest".
- If the array **changes**, switch to a Fenwick tree or segment tree.

## Interview Follow-ups

- 2D range sum (LC 304) with a 2D prefix table.
- Point updates + range sums (LC 307): Fenwick / segment tree.
- Product of array except self: prefix × suffix products.
