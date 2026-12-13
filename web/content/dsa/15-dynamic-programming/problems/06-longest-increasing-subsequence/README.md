---
title: Longest Increasing Subsequence
slug: longest-increasing-subsequence
difficulty: Medium
order: 6
patterns: [dynamic-programming, lis, binary-search]
companies: [Google, Microsoft, Amazon, Meta, Apple]
leetcode: https://leetcode.com/problems/longest-increasing-subsequence/
visualizer: lis
---

## Problem

Given an integer array `nums`, return the length of the longest **strictly increasing
subsequence** (elements in original order, not necessarily contiguous).

## Examples

```text
Input:  nums = [10, 9, 2, 5, 3, 7, 101, 18]
Output: 4
Explanation: [2, 3, 7, 101] (or [2, 3, 7, 18], [2, 5, 7, 101] ...) has length 4.
```

```text
Input:  nums = [0, 1, 0, 3, 2, 3]
Output: 4
Explanation: [0, 1, 2, 3].
```

```text
Input:  nums = [7, 7, 7, 7]
Output: 1
Explanation: Strictly increasing — equal values don't extend.
```

## Constraints

- `1 <= nums.length <= 2500`
- `-10^4 <= nums[i] <= 10^4`
- Follow-up: can you do it in `O(n log n)`?

## Intuition

Two natural ways to define the subproblem:

1. **Take / skip with the previous element** — at index `i`, knowing the last taken index
   `prev`, either skip `nums[i]` or take it (if `nums[i] > nums[prev]`). State `(i, prev)`.
2. **"Ending at i"** — `dp[i]` = length of the LIS that **ends exactly at** `nums[i]`. Then
   `dp[i] = 1 + max(dp[j])` over all `j < i` with `nums[j] < nums[i]`. The answer is
   `max(dp[i])` — the LIS can end anywhere.

Version 2 is the classic DP:

| Step | Answer |
|---|---|
| State | `dp[i]` = length of the longest increasing subsequence ending at index `i` |
| Transition | `dp[i] = 1 + max{ dp[j] : j < i, nums[j] < nums[i] }` (or 1 if none) |
| Base case | `dp[i] = 1` (the element alone) |
| Order | `i = 0..n-1`, inner `j = 0..i-1` |
| Answer | `max over i of dp[i]` |

## Approach 1: Brute Force

**Recursion** with take/skip, tracking the previously taken index:

```cpp
int lis(int i, int prev) {                    // prev = -1 means nothing taken yet
    if (i == n) return 0;
    int skip = lis(i + 1, prev);
    int take = 0;
    if (prev == -1 || nums[i] > nums[prev]) take = 1 + lis(i + 1, i);
    return max(skip, take);
}
// answer = lis(0, -1)
```

Explores all `2^n` subsequences → `O(2^n)` time, `O(n)` stack.

## Approach 2: Optimal

### 2a. Memoization

1. State `(i, prev)` has `n × (n+1)` values; shift `prev` by 1 so `-1` maps to column 0.
2. `memo[i][prev+1] = -1` initially; cache each result of the recursion above.
3. Time `O(n²)`, space `O(n²)` — works but memory-heavy for `n = 2500` (6.25M ints ≈ 25 MB).

### 2b. Tabulation O(n²) ("ending at i")

1. `dp[i] = 1` for all `i`.
2. For each `i`, for each `j < i`: if `nums[j] < nums[i]`, `dp[i] = max(dp[i], dp[j] + 1)`.
3. Answer `max(dp)`. Time `O(n²)`, space `O(n)`.

### 2c. O(n log n) — patience sorting / tails array

1. Keep `tails`, where `tails[k]` = the **smallest possible tail** of any increasing subsequence
   of length `k+1` seen so far. `tails` is always strictly increasing.
2. For each `x`: find the first `tails[k] >= x` with `lower_bound`.
   - If none → `x` extends the longest subsequence: `push_back(x)`.
   - Else → replace `tails[k] = x` (same length, smaller tail = more room to grow later).
3. Answer `tails.size()`.

Note: `tails` is **not** itself an LIS — only its length is meaningful.

## Dry Run

`nums = [10, 9, 2, 5, 3, 7, 101, 18]`

**O(n²) DP table:**

| i | nums[i] | smaller earlier elements (j: dp[j]) | dp[i] |
|---|---|---|---|
| 0 | 10 | – | 1 |
| 1 | 9 | – | 1 |
| 2 | 2 | – | 1 |
| 3 | 5 | 2 (1) | 2 |
| 4 | 3 | 2 (1) | 2 |
| 5 | 7 | 2 (1), 5 (2), 3 (2) | 3 |
| 6 | 101 | 10 (1), 9 (1), 2 (1), 5 (2), 3 (2), 7 (3) | 4 |
| 7 | 18 | 10, 9, 2, 5, 3, 7 (3) | 4 |

`dp = [1, 1, 1, 2, 2, 3, 4, 4]` → max = **4**.

**Tails (O(n log n)):**

| x | lower_bound position | action | tails |
|---|---|---|---|
| 10 | end | push | [10] |
| 9 | 0 | replace 10 | [9] |
| 2 | 0 | replace 9 | [2] |
| 5 | end | push | [2, 5] |
| 3 | 1 | replace 5 | [2, 3] |
| 7 | end | push | [2, 3, 7] |
| 101 | end | push | [2, 3, 7, 101] |
| 18 | 3 | replace 101 | [2, 3, 7, 18] |

Length = **4**.

## Complexity

| Version | Time | Space |
|---|---|---|
| Recursion | O(2ⁿ) | O(n) |
| Memoization (i, prev) | O(n²) | O(n²) |
| Tabulation (ending at i) | O(n²) | O(n) |
| Tails + binary search | O(n log n) | O(n) |

## Edge Cases

- Single element → 1.
- All equal → 1 (strict). For **non-decreasing**, use `upper_bound` instead of `lower_bound`.
- Strictly decreasing → 1.
- Negative numbers — no special handling needed.

## Follow-ups & Interview Tips

- **Print the LIS:** in the O(n²) DP store `parent[i] = j` that gave the max, then walk back from
  the argmax. In the tails method, store indices and a parent array.
- **Number of LIS (LC 673):** keep `count[i]` alongside `dp[i]`.
- **Russian Doll Envelopes:** sort by width asc, height **desc**, then LIS on heights.
- **Longest chain of pairs / Maximum length of pair chain:** LIS or greedy by end.
- **Why does replacing in tails work?** A smaller tail for the same length can only help future
  elements extend it — an exchange argument. Explain this; interviewers ask.
- Present O(n²) first (clear DP), then offer O(n log n).

## Related Problems

- [Number of Longest Increasing Subsequence](https://leetcode.com/problems/number-of-longest-increasing-subsequence/)
- [Russian Doll Envelopes](https://leetcode.com/problems/russian-doll-envelopes/)
- [Largest Divisible Subset](https://leetcode.com/problems/largest-divisible-subset/)
- [Maximum Length of Pair Chain](https://leetcode.com/problems/maximum-length-of-pair-chain/)
- [Increasing Triplet Subsequence](https://leetcode.com/problems/increasing-triplet-subsequence/)
