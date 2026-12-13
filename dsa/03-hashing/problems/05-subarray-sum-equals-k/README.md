---
title: Subarray Sum Equals K
slug: subarray-sum-equals-k
difficulty: Medium
order: 5
patterns: [hashing, prefix-sum]
companies: [Meta, Amazon, Google, Microsoft, Goldman Sachs]
leetcode: https://leetcode.com/problems/subarray-sum-equals-k/
---

## Problem

Given an integer array `nums` (which may contain **negative** numbers) and an integer `k`, return
the **number** of contiguous, non-empty subarrays whose sum equals `k`.

## Examples

```text
Input:  nums = [1, 1, 1], k = 2
Output: 2
Explanation: [1,1] at indices 0..1 and [1,1] at indices 1..2.
```

```text
Input:  nums = [1, 2, 3], k = 3
Output: 2
Explanation: [1,2] and [3].
```

```text
Input:  nums = [3, 4, 7, 2, -3, 1, 4, 2], k = 7
Output: 4
Explanation: [3,4], [7], [7,2,-3,1], [1,4,2].
```

## Constraints

- `1 ≤ nums.length ≤ 2 · 10⁴`
- `-1000 ≤ nums[i] ≤ 1000`
- `-10⁷ ≤ k ≤ 10⁷`

## Intuition

**Why not sliding window?** A window works when adding elements only increases the sum. Negative
numbers break that: a window might need to grow *and* shrink unpredictably. Clue: "negative numbers"
+ "subarray sum" → **prefix sums + hash map**.

Let `pre[j]` = sum of `nums[0..j]`. The sum of `nums[i+1..j]` is `pre[j] − pre[i]`. We want this
to equal `k`:

```
 pre[j] - pre[i] = k   <=>   pre[i] = pre[j] - k
```

So at each index `j`, the number of subarrays **ending at j** with sum `k` equals **how many earlier
prefix sums equal `pre[j] − k`**. Keep a hash map `prefixSum → count` of prefixes seen so far.

```
 nums:      1     2     3
 pre:   0   1     3     6
        ^ seed: the empty prefix (lets subarrays start at index 0)

 j=1 pre=3: need 3-3=0 -> seen once  -> [1,2]
 j=2 pre=6: need 6-3=3 -> seen once  -> [3]
```

## Approach 1: Brute Force

For every start `i`, extend `j` keeping a running sum; count when it equals `k`. O(n²) time,
O(1) space — 4·10⁸ at `n = 2·10⁴`, too slow in practice.

## Approach 2: Optimal

1. `unordered_map<int,int> cnt = {{0, 1}}` — the empty prefix.
2. `pre = 0`, `ans = 0`.
3. For each `x` in `nums`:
   1. `pre += x`.
   2. `ans += cnt[pre − k]` (use `find` to avoid inserting zeros).
   3. `cnt[pre]++`.
4. Return `ans`.

Order matters: look up **before** inserting the current prefix, otherwise with `k = 0` you'd count
an empty subarray.

## Dry Run

`nums = [1, 1, 1]`, `k = 2`

| j | x | pre | need = pre − k | cnt[need] | ans | cnt after |
|---|---|---|---|---|---|---|
| — | — | 0 | — | — | 0 | {0:1} |
| 0 | 1 | 1 | -1 | 0 | 0 | {0:1, 1:1} |
| 1 | 1 | 2 | 0 | 1 | 1 | {0:1, 1:1, 2:1} |
| 2 | 1 | 3 | 1 | 1 | **2** | {0:1, 1:1, 2:1, 3:1} |

## Complexity

- **Time:** O(n) average — one pass with O(1) map operations.
- **Space:** O(n) — up to n distinct prefix sums.

## Edge Cases

- `k = 0` → counts subarrays summing to zero; works thanks to lookup-before-insert.
- Negative numbers → handled naturally.
- Whole array sums to `k` → found via the `{0:1}` seed.
- Prefix sums here fit in `int` (≤ 2·10⁷); use `long long` for larger constraints.

## Follow-ups & Interview Tips

- **Longest subarray with sum k** → store the **first index** of each prefix sum instead of counts.
- **Subarray sums divisible by k** → key on `((pre % k) + k) % k`.
- **Count subarrays with XOR = k** → same idea with `pre ^ k`.
- **Binary array, equal 0s and 1s** → map 0 → −1 and find longest sum-0 subarray.
- If all numbers are **positive**, mention the O(1)-space sliding window alternative.

## Related Problems

- [Range Sum Query](../../../01-arrays/problems/01-range-sum-query/)
- [Subarray Sums Divisible by K](https://leetcode.com/problems/subarray-sums-divisible-by-k/)
- [Contiguous Array](https://leetcode.com/problems/contiguous-array/)
- [Longest Sub-Array with Sum K (GFG)](https://www.geeksforgeeks.org/problems/longest-sub-array-with-sum-k0809/1)
