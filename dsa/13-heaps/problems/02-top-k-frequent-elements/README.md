---
title: Top K Frequent Elements
slug: top-k-frequent-elements
difficulty: Medium
order: 2
patterns: [heap, hashing, bucket-sort, top-k]
companies: [Amazon, Meta, Google, Uber, Microsoft]
leetcode: https://leetcode.com/problems/top-k-frequent-elements/
---

## Problem

Given an integer array `nums` and an integer `k`, return the `k` **most frequent** elements, in
any order. The answer is guaranteed to be unique.

## Examples

```text
Input:  nums = [1,1,1,2,2,3], k = 2
Output: [1,2]
Explanation: 1 appears 3 times, 2 appears 2 times, 3 appears once.
```

```text
Input:  nums = [1], k = 1
Output: [1]
```

```text
Input:  nums = [4,4,5,5,5,6,7,7,7,7], k = 2
Output: [7,5]
Explanation: counts 7->4, 5->3, 4->2, 6->1.
```

## Constraints

- `1 <= nums.length <= 10^5`
- `-10^4 <= nums[i] <= 10^4`
- `k` is in `[1, number of distinct elements]`; the answer is unique.
- Follow-up: better than O(n log n).

## Intuition

Two sub-problems:

1. **How often does each value appear?** → a hashmap `value → count`. O(n).
2. **Which k values have the highest counts?** → a classic **top-K** problem over the `m` distinct
   values. Use a **min-heap of size k keyed by count**: the root is the least frequent of the
   current top k and gets evicted when something more frequent arrives.

```text
nums = [1,1,1,2,2,3]
count: {1:3, 2:2, 3:1}
heap (min by count), k=2:
  push (3,1)              -> {(3,1)}
  push (2,2)              -> {(2,2),(3,1)}
  push (1,3) size 3 > 2   -> pop (1,3) -> {(2,2),(3,1)}
answer: values 2 and 1
```

Even better: counts are bounded by `n`, so **bucket sort** by frequency gives O(n).

## Approach 1: Brute Force

Count with a hashmap, copy the `(count, value)` pairs into a vector, sort descending by count, take
the first k.

- **Time O(n + m log m)** where m = distinct values (O(n log n) worst). **Space O(m)**.

## Approach 2: Optimal

Heap (O(n log k)):

1. Count frequencies in `unordered_map<int,int> cnt`.
2. Min-heap of pairs `(count, value)` — `priority_queue<pair<int,int>, vector<pair<int,int>>, greater<>>`.
3. For each `(value, count)`: push `(count, value)`; if size > k, pop.
4. Pop everything into the answer.

Bucket sort (O(n)):

1. Count frequencies.
2. `buckets[f]` = list of values that appear exactly `f` times (`f` ranges 1..n).
3. Walk `f` from `n` down to 1, collecting values until you have k.

## Dry Run

Example 3: `nums = [4,4,5,5,5,6,7,7,7,7]`, `k = 2`, counts `{4:2, 5:3, 6:1, 7:4}`
(iteration order of an `unordered_map` may differ; the result is the same).

| push (count,value) | heap after push | size > 2? | heap after |
|---|---|---|---|
| (2,4) | {(2,4)} | no | {(2,4)} |
| (3,5) | {(2,4),(3,5)} | no | {(2,4),(3,5)} |
| (1,6) | {(1,6),(2,4),(3,5)} | yes → pop (1,6) | {(2,4),(3,5)} |
| (4,7) | {(2,4),(3,5),(4,7)} | yes → pop (2,4) | {(3,5),(4,7)} |

Answer: `[5, 7]` (any order).

## Complexity

- **Heap: Time O(n + m log k)**, **Space O(m + k)** — m distinct values.
- **Bucket sort: Time O(n)**, **Space O(n)**.

## Edge Cases

- `k` equals the number of distinct values → return all of them.
- All elements identical → one value, `k = 1`.
- Negative numbers — fine as hashmap keys (but not as array indices — don't use a count array
  without offsetting).
- Ties in frequency — the problem guarantees a unique answer; in general clarify tie-breaking.

## Follow-ups & Interview Tips

- Mention **all three**: sort (n log n), heap (n log k), bucket (n). Pick the heap for streaming /
  very large n with small k; bucket when n fits in memory.
- **Quickselect on frequencies** gives O(m) average.
- **Top K Frequent Words** (LC 692): ties broken lexicographically → custom comparator.
- **Streaming top-K** (heavy hitters) at scale: Count-Min Sketch + heap — a system-design talking point.

## Related Problems

- [Top K Frequent Words](https://leetcode.com/problems/top-k-frequent-words/)
- [Sort Characters By Frequency](https://leetcode.com/problems/sort-characters-by-frequency/)
- [Kth Largest Element in an Array](https://leetcode.com/problems/kth-largest-element-in-an-array/)
- [K Closest Points to Origin](https://leetcode.com/problems/k-closest-points-to-origin/)
- [GFG – Top K Frequent Elements in Array](https://www.geeksforgeeks.org/problems/top-k-frequent-elements-in-array/1)
