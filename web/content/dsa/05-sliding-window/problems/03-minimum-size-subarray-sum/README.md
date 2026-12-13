---
title: Minimum Size Subarray Sum
slug: minimum-size-subarray-sum
difficulty: Medium
order: 3
patterns: [sliding-window, array, binary-search]
companies: [Goldman Sachs, Amazon, Meta, Microsoft]
leetcode: https://leetcode.com/problems/minimum-size-subarray-sum/
---

## Problem

Given an array of **positive** integers `nums` and a positive integer `target`, return the
**minimal length** of a contiguous subarray whose sum is **greater than or equal to** `target`.
If no such subarray exists, return `0`.

## Examples

```text
Input:  target = 7, nums = [2,3,1,2,4,3]
Output: 2
Explanation: [4,3] has sum 7 and length 2; no length-1 subarray reaches 7.
```

```text
Input:  target = 4, nums = [1,4,4]
Output: 1
Explanation: [4] alone is enough.
```

```text
Input:  target = 11, nums = [1,1,1,1,1,1,1,1]
Output: 0
Explanation: the total is 8 < 11, so no subarray works.
```

## Constraints

- `1 <= target <= 10^9`
- `1 <= nums.length <= 10^5`
- `1 <= nums[i] <= 10^4` (all **positive** — this is what makes the window work)

## Intuition

"**Minimal length contiguous subarray** with sum ≥ target" → *shortest valid* variable window.

Because every number is positive:
- extending the window (`right++`) **only increases** the sum;
- shrinking it (`left++`) **only decreases** the sum.

So once the window is valid (sum ≥ target), we greedily shrink from the left as long as it stays
valid, recording the length each time. When it becomes invalid, we expand again.

## Approach 1: Brute Force

For every start `i`, add elements `j = i, i+1, …` until the sum reaches `target`; record `j−i+1`
and break (longer subarrays from `i` can't be shorter).

- Time: **O(n²)**.
- Space: **O(1)**.

(An O(n log n) middle ground: prefix sums + binary search for each start — a good follow-up.)

## Approach 2: Optimal

1. `left = 0`, `sum = 0`, `best = INT_MAX`.
2. For each `right`:
   1. `sum += nums[right]`.
   2. **While** `sum >= target`:
      - `best = min(best, right − left + 1)`;
      - `sum -= nums[left]`, `left++`.
3. Return `best == INT_MAX ? 0 : best`.

## Dry Run

`target = 7, nums = [2,3,1,2,4,3]`

| right | nums[right] | sum after add | shrink steps (record len, remove) | left after | best |
|---|---|---|---|---|---|
| 0 | 2 | 2 | – | 0 | ∞ |
| 1 | 3 | 5 | – | 0 | ∞ |
| 2 | 1 | 6 | – | 0 | ∞ |
| 3 | 2 | 8 | len 4 → remove 2 → sum 6 | 1 | 4 |
| 4 | 4 | 10 | len 4 → remove 3 → sum 7; len 3 → remove 1 → sum 6 | 3 | 3 |
| 5 | 3 | 9 | len 3 → remove 2 → sum 7; len 2 → remove 4 → sum 3 | 5 | **2** |

Answer: **2**.

## Complexity

- **Time: O(n)** — `right` moves n times, `left` moves at most n times in total.
- **Space: O(1)**.

## Edge Cases

- Total sum < target → return 0 (don't return `INT_MAX`).
- A single element ≥ target → answer 1.
- The whole array is needed → answer n.
- With **negative numbers** this approach is wrong — use prefix sums + monotonic deque
  ([Shortest Subarray with Sum at Least K](https://leetcode.com/problems/shortest-subarray-with-sum-at-least-k/)).

## Follow-ups & Interview Tips

- The interviewer often asks for the **O(n log n)** version: build prefix sums `P` (strictly
  increasing since nums > 0) and for each `i` binary-search the first `j` with `P[j] − P[i] ≥ target`.
- Point out *why* positivity matters — it shows you understand when sliding window is valid.

## Related Problems

- [Maximum Sum Subarray of Size K](../01-max-sum-subarray-size-k/)
- [Minimum Window Substring](https://leetcode.com/problems/minimum-window-substring/)
- [Shortest Subarray with Sum at Least K](https://leetcode.com/problems/shortest-subarray-with-sum-at-least-k/)
- [Subarray Product Less Than K](https://leetcode.com/problems/subarray-product-less-than-k/)
