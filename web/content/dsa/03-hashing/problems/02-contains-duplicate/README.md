---
title: Contains Duplicate
slug: contains-duplicate
difficulty: Easy
order: 2
patterns: [hashing, set, sorting]
companies: [Amazon, Apple, Adobe, Microsoft]
leetcode: https://leetcode.com/problems/contains-duplicate/
---

## Problem

Given an integer array `nums`, return `true` if any value appears **at least twice**, and `false`
if every element is distinct.

## Examples

```text
Input:  nums = [1, 2, 3, 1]
Output: true
Explanation: 1 appears at index 0 and 3.
```

```text
Input:  nums = [1, 2, 3, 4]
Output: false
```

```text
Input:  nums = [1, 1, 1, 3, 3, 4, 3, 2, 4, 2]
Output: true
```

## Constraints

- `1 ≤ nums.length ≤ 10⁵`
- `-10⁹ ≤ nums[i] ≤ 10⁹`

## Intuition

"Have I seen this value before?" is exactly what a **hash set** answers in O(1). Walk the array,
and for each value try to insert it: if it's already in the set, we found a duplicate.

```
 nums:  1   2   3   1
 set :  {1} {1,2} {1,2,3}  -> insert 1 fails (already present) -> true
```

`unordered_set::insert` returns a `pair<iterator, bool>`; the `bool` is `false` when the element
already existed — a neat one-liner check.

## Approach 1: Brute Force

Compare every pair `i < j`: O(n²) time → 5·10⁹ at `n = 10⁵`, too slow.

**Sorting** (better): sort, then duplicates are neighbours — check `nums[i] == nums[i-1]`.
O(n log n) time, O(1) extra space (if modifying the input is allowed). A great answer when memory
is tight.

## Approach 2: Optimal

1. Create an empty `unordered_set<int> seen`.
2. For each `x` in `nums`: if `!seen.insert(x).second` → return true.
3. Return false.

## Dry Run

`nums = [1, 2, 3, 1]`

| i | x | seen before | insert succeeded? | action |
|---|---|---|---|---|
| 0 | 1 | {} | yes | continue |
| 1 | 2 | {1} | yes | continue |
| 2 | 3 | {1, 2} | yes | continue |
| 3 | 1 | {1, 2, 3} | **no** | return **true** |

## Complexity

- **Time:** O(n) average — n inserts at O(1) each.
- **Space:** O(n) — the set can hold all distinct elements.

| Approach | Time | Space |
|---|---|---|
| Brute force pairs | O(n²) | O(1) |
| Sort + neighbours | O(n log n) | O(1)* |
| Hash set | O(n) | O(n) |

\* plus sort's O(log n) stack; and it mutates the input.

## Edge Cases

- Single element → false.
- All identical → true at the second element (early exit).
- Large negative/positive values — irrelevant for hashing.

## Follow-ups & Interview Tips

- Mention the **time vs space** trade-off and ask which the interviewer prefers.
- One-liner: `return unordered_set<int>(nums.begin(), nums.end()).size() < nums.size();` — fine
  but doesn't exit early.
- **Contains Duplicate II** (duplicates within distance k) → map value → last index, or a sliding
  window set of size k.
- **Contains Duplicate III** (values within t, indices within k) → ordered `set` with
  `lower_bound`, or bucketing.

## Related Problems

- [Contains Duplicate II](https://leetcode.com/problems/contains-duplicate-ii/)
- [Contains Duplicate III](https://leetcode.com/problems/contains-duplicate-iii/)
- [Find the Duplicate Number](https://leetcode.com/problems/find-the-duplicate-number/)
- [Two Sum](../01-two-sum/)
