---
title: "Subarray sum divisible by k"
number: 26
slug: 026-subarray-sum-divisible-by-k
level: Advanced
difficulty: Medium
patterns: [prefix-sum, hashing]
link: https://leetcode.com/problems/subarray-sums-divisible-by-k/
---

## Problem

Given an integer array `nums` (may contain negatives) and a positive integer `k`, return the
number of non-empty **contiguous** subarrays whose sum is divisible by `k`.

- Input: `vector<int> nums`, `int k`
- Output: count of such subarrays

## Example

```text
Input:  nums = [4, 5, 0, -2, -3, 1], k = 5
Output: 7
The subarrays: [4,5,0,-2,-3,1], [5], [5,0], [5,0,-2,-3], [0], [0,-2,-3], [-2,-3]
```

## Approach

**Intuition.** The sum of `nums[i+1..j]` equals `prefix[j] − prefix[i]`. That difference is
divisible by `k` exactly when `prefix[j] % k == prefix[i] % k`. So instead of checking pairs of
indices, count how many earlier prefixes share the current remainder. A running prefix of 0
(empty prefix) counts as remainder 0 seen once before we start.

Brute force: compute every subarray sum with two loops, O(n²).

1. `cnt[0] = 1` (empty prefix), `sum = 0`, `ans = 0`.
2. For each `x`: `sum += x`; `r = ((sum % k) + k) % k` (normalize negatives).
3. `ans += cnt[r]` (every earlier prefix with the same remainder forms a valid subarray), then
   `cnt[r]++`.
4. Return `ans`.

## Dry Run

`nums = [4, 5, 0, -2, -3, 1]`, `k = 5`, start `cnt = {0:1}`

| i | x | sum | r | cnt[r] before | ans |
|---|---|-----|---|---------------|-----|
| 0 | 4 | 4 | 4 | 0 | 0 |
| 1 | 5 | 9 | 4 | 1 | 1 |
| 2 | 0 | 9 | 4 | 2 | 3 |
| 3 | -2 | 7 | 2 | 0 | 3 |
| 4 | -3 | 4 | 4 | 3 | 6 |
| 5 | 1 | 5 | 0 | 1 | 7 |

## Complexity

- **Time:** O(n). One pass with O(1) array lookups.
- **Space:** O(k). The remainder counts fit in a vector of size `k`.

## Edge Cases

- Negative sums: C++ `%` can return a negative value, so normalize with `+ k`.
- `k = 1`: every subarray qualifies, answer `n(n+1)/2`.
- All zeros: every subarray qualifies.
- Large counts: use `long long` for the answer.

## Tips & Tricks

- Recognize it: "count subarrays whose sum is X / divisible by k" → **prefix sum + hashmap of
  counts**.
- Remember: "equal remainders ⇒ difference divisible".
- Always seed `cnt[0] = 1`, otherwise subarrays starting at index 0 are missed.
- Common mistake: forgetting the negative-modulo fix in C++ and Java.
- Sibling problem: Subarray Sum Equals K stores `prefix` itself instead of `prefix % k`.

## Interview Follow-ups

- Continuous Subarray Sum (LeetCode 523): does a subarray of length ≥ 2 with sum multiple of `k`
  exist? Store the **first index** of each remainder.
- Longest subarray with sum divisible by `k` (store first index, maximize `j − i`).
- Make Sum Divisible by P (LeetCode 1590): remove the shortest subarray.
- Count subarrays with sum exactly `k` (LeetCode 560).
