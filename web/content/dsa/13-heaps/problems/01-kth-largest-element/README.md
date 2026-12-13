---
title: Kth Largest Element in an Array
slug: kth-largest-element
difficulty: Medium
order: 1
patterns: [heap, top-k, quickselect]
companies: [Meta, Amazon, Microsoft, Google, LinkedIn]
leetcode: https://leetcode.com/problems/kth-largest-element-in-an-array/
visualizer: heap-push-pop
---

## Problem

Given an integer array `nums` and an integer `k`, return the **k-th largest** element in sorted
order (not the k-th distinct). Try to do better than sorting.

## Examples

```text
Input:  nums = [3,2,1,5,6,4], k = 2
Output: 5
Explanation: sorted descending = 6 5 4 3 2 1 -> 2nd is 5.
```

```text
Input:  nums = [3,2,3,1,2,4,5,5,6], k = 4
Output: 4
Explanation: sorted descending = 6 5 5 4 3 3 2 2 1 -> 4th is 4 (duplicates count).
```

## Constraints

- `1 <= k <= nums.length <= 10^5`
- `-10^4 <= nums[i] <= 10^4`

## Intuition

We don't need the whole array sorted — only to know the **top k** values. Imagine a VIP room with
exactly `k` seats holding the k largest numbers seen so far. When a new number arrives, it gets in
only if it beats the **weakest person in the room** — who then leaves.

To find "the weakest in the room" instantly we use a **min-heap** of size k. At the end, the room
contains the k largest numbers, and the weakest of them (the heap's root) is the **k-th largest**.

```text
nums = [3,2,1,5,6,4], k = 2           heap (min on top)
 3 -> {3}
 2 -> {2,3}
 1 -> {1,2,3} too big -> pop 1 -> {2,3}
 5 -> {2,3,5}         -> pop 2 -> {3,5}
 6 -> {3,5,6}         -> pop 3 -> {5,6}
 4 -> {4,5,6}         -> pop 4 -> {5,6}
answer = top = 5
```

## Approach 1: Brute Force

Sort in descending order and return `nums[k-1]`.

- **Time O(n log n)**, **Space O(1)–O(log n)** (sort's recursion). Simple and often acceptable,
  but the interviewer wants something better.

## Approach 2: Optimal

Min-heap of size k:

1. Create a min-heap `pq` (`priority_queue<int, vector<int>, greater<int>>`).
2. For each `x` in `nums`:
   1. Push `x`.
   2. If `pq.size() > k`, pop (removes the smallest — it can't be in the top k).
3. Return `pq.top()`.

Alternative (average O(n)): **Quickselect** — partition like quicksort around a pivot, then recurse
only into the side that contains index `n-k`. In C++: `nth_element(nums.begin(), nums.begin() + n - k, nums.end())`.

## Dry Run

Example 1: `nums = [3,2,1,5,6,4]`, `k = 2`

| i | x | after push | size > k? | after pop | top |
|---|---|---|---|---|---|
| 0 | 3 | {3} | no | {3} | 3 |
| 1 | 2 | {2,3} | no | {2,3} | 2 |
| 2 | 1 | {1,2,3} | yes → pop 1 | {2,3} | 2 |
| 3 | 5 | {2,3,5} | yes → pop 2 | {3,5} | 3 |
| 4 | 6 | {3,5,6} | yes → pop 3 | {5,6} | 5 |
| 5 | 4 | {4,5,6} | yes → pop 4 | {5,6} | **5** |

## Complexity

- **Time: O(n log k)** — n pushes/pops on a heap of size ≤ k+1.
- **Space: O(k)** — the heap.
- Quickselect: O(n) average, O(n^2) worst (mitigated by random pivots), O(1) extra space.

## Edge Cases

- `k = 1` → maximum; `k = n` → minimum.
- Duplicates — they count separately (Example 2), and the heap handles them naturally.
- All equal values → that value.
- Negative numbers — no special handling.

## Follow-ups & Interview Tips

- **Streaming input** (LC 703 *Kth Largest in a Stream*): the size-k heap is the only approach that
  works — quickselect needs the whole array.
- Discuss **heap vs quickselect** trade-off: O(n log k) guaranteed + streaming vs O(n) average.
- **k-th smallest**: max-heap of size k (mirror logic).
- Values in a small range (here −10^4..10^4) → **counting sort** gives O(n + range).
- Say why it's a *min*-heap even though we want *large* values — a classic check of understanding.

## Related Problems

- [Kth Largest Element in a Stream](https://leetcode.com/problems/kth-largest-element-in-a-stream/)
- [Top K Frequent Elements](https://leetcode.com/problems/top-k-frequent-elements/)
- [K Closest Points to Origin](https://leetcode.com/problems/k-closest-points-to-origin/)
- [Third Maximum Number](https://leetcode.com/problems/third-maximum-number/)
- [GFG – k largest elements](https://www.geeksforgeeks.org/problems/k-largest-elements4206/1)
