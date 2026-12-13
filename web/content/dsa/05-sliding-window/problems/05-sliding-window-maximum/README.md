---
title: Sliding Window Maximum
slug: sliding-window-maximum
difficulty: Hard
order: 5
patterns: [sliding-window, monotonic-deque, queue]
companies: [Amazon, Google, Microsoft, Citadel, Meta]
leetcode: https://leetcode.com/problems/sliding-window-maximum/
---

## Problem

Given an integer array `nums` and a window size `k`, a window slides from the far left to the far
right one step at a time. Return an array containing the **maximum** of each window.

## Examples

```text
Input:  nums = [1,3,-1,-3,5,3,6,7], k = 3
Output: [3,3,5,5,6,7]
Explanation:
  [1  3  -1] -3  5  3  6  7   → 3
   1 [3  -1  -3] 5  3  6  7   → 3
   1  3 [-1  -3  5] 3  6  7   → 5
   1  3  -1 [-3  5  3] 6  7   → 5
   1  3  -1  -3 [5  3  6] 7   → 6
   1  3  -1  -3  5 [3  6  7]  → 7
```

```text
Input:  nums = [1], k = 1
Output: [1]
```

```text
Input:  nums = [9,8,7,6], k = 2
Output: [9,8,7]
```

## Constraints

- `1 <= nums.length <= 10^5`
- `-10^4 <= nums[i] <= 10^4`
- `1 <= k <= nums.length`

## Intuition

A running **sum** is easy to update when an element leaves, but a running **max** is not: if the
max leaves, what's the next max? We need to remember *candidates*.

Key observation: if `nums[j] >= nums[i]` and `j > i`, then `nums[i]` can **never** be the max of any
future window — `j` is bigger and stays in the window longer. So `i` is useless and can be thrown
away.

Keeping only useful candidates gives a deque of indices whose values are **strictly decreasing**
from front to back. The front is the current max.

```text
deque (values)   new value 5 arrives
[3, -1, -3]  →   pop -3 (≤5), pop -1 (≤5), pop 3 (≤5)  →  [5]
```

## Approach 1: Brute Force

For each of the `n−k+1` windows, scan its `k` elements for the max.

- Time: **O(n·k)** — 10^10 in the worst case, too slow.
- Space: **O(1)** extra.

(Middle ground: a max-heap or `multiset` of the window → O(n log k).)

## Approach 2: Optimal

Monotonic decreasing deque `dq` of **indices**:

1. For each index `i`:
   1. **Expire:** if `dq.front() <= i − k`, pop it from the front (it left the window).
   2. **Maintain order:** while `nums[dq.back()] <= nums[i]`, pop from the back (useless candidates).
   3. Push `i` to the back.
   4. If `i >= k − 1`, the window is full → append `nums[dq.front()]` to the answer.
2. Return the answer.

## Dry Run

`nums = [1,3,-1,-3,5,3,6,7], k = 3` (deque shown as `index:value`)

| i | nums[i] | expire front? | pop back | deque after push | output |
|---|---|---|---|---|---|
| 0 | 1 | – | – | [0:1] | – |
| 1 | 3 | – | 0:1 | [1:3] | – |
| 2 | -1 | – | – | [1:3, 2:-1] | 3 |
| 3 | -3 | – | – | [1:3, 2:-1, 3:-3] | 3 |
| 4 | 5 | 1 ≤ 1 → pop 1:3 | 3:-3, 2:-1 | [4:5] | 5 |
| 5 | 3 | – | – | [4:5, 5:3] | 5 |
| 6 | 6 | – | 5:3, 4:5 | [6:6] | 6 |
| 7 | 7 | – | 6:6 | [7:7] | 7 |

Output: **[3,3,5,5,6,7]**.

## Complexity

- **Time: O(n)** — each index is pushed once and popped at most once (front or back).
- **Space: O(k)** for the deque, plus O(n−k+1) for the output.

## Edge Cases

- `k == 1` → output equals the input.
- `k == n` → single value, the global max.
- Strictly decreasing input → the deque grows to size k and expiry from the front does the work.
- Duplicates → popping with `<=` keeps the newest equal value, which is fine (and keeps the deque smaller).

## Follow-ups & Interview Tips

- Explain the **"useless candidate"** argument clearly — it's the heart of the solution.
- Sliding window **minimum** → same code with an increasing deque.
- Mention the O(n log k) heap/multiset version first if you're unsure; then optimise.
- The same deque powers DP optimisations, e.g. [Jump Game VI](https://leetcode.com/problems/jump-game-vi/) and [Constrained Subsequence Sum](https://leetcode.com/problems/constrained-subsequence-sum/).

## Related Problems

- [Maximum Sum Subarray of Size K](../01-max-sum-subarray-size-k/)
- [Min Stack](https://leetcode.com/problems/min-stack/)
- [Shortest Subarray with Sum at Least K](https://leetcode.com/problems/shortest-subarray-with-sum-at-least-k/)
- [Longest Continuous Subarray With Absolute Diff Less Than or Equal to Limit](https://leetcode.com/problems/longest-continuous-subarray-with-absolute-diff-less-than-or-equal-to-limit/)
