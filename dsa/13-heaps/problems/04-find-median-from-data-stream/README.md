---
title: Find Median from Data Stream
slug: find-median-from-data-stream
difficulty: Hard
order: 4
patterns: [heap, two-heaps, design, streaming]
companies: [Amazon, Google, Meta, Apple, Microsoft]
leetcode: https://leetcode.com/problems/find-median-from-data-stream/
---

## Problem

The **median** is the middle value of a sorted list; with an even count it is the average of the
two middle values. Design a `MedianFinder` class:

- `addNum(int num)` — add a number from the stream.
- `findMedian()` — return the median of all numbers added so far.

## Examples

```text
Input:
  ["MedianFinder","addNum","addNum","findMedian","addNum","findMedian"]
  [[],[1],[2],[],[3],[]]
Output:
  [null,null,null,1.5,null,2.0]
Explanation:
  after 1, 2    -> sorted [1,2]   -> (1+2)/2 = 1.5
  after 1, 2, 3 -> sorted [1,2,3] -> 2
```

```text
Input:  add 5, add 15, add 1, add 3 (median after each)
Output: 5.0, 10.0, 5.0, 4.0
Explanation:
  [5] -> 5;  [5,15] -> 10;  [1,5,15] -> 5;  [1,3,5,15] -> (3+5)/2 = 4
```

## Constraints

- `-10^5 <= num <= 10^5`
- `findMedian` is called only after at least one `addNum`.
- Up to `5 * 10^4` calls in total.

## Intuition

The median only depends on the **middle** of the sorted data. Split the numbers into two halves:

```text
       smaller half              larger half
   [ 1  3  5 ]  max = 5  |  min = 15  [ 15 ]
          max-heap "lo"  |  min-heap "hi"
```

- `lo` = **max-heap** holding the smaller half → its top is the largest of the small numbers.
- `hi` = **min-heap** holding the larger half → its top is the smallest of the large numbers.

If we keep `lo.size() == hi.size()` or `lo.size() == hi.size() + 1`, then:

- odd count → median = `lo.top()`
- even count → median = `(lo.top() + hi.top()) / 2.0`

Both tops are O(1); each insert is O(log n).

## Approach 1: Brute Force

Keep a vector. On `addNum`, insert in sorted position (binary search + shift, O(n)); on
`findMedian`, read the middle (O(1)). Or append and sort on every query (O(n log n)).

- **addNum O(n)**, findMedian O(1), Space O(n). Too slow for 5·10^4 operations in the worst case
  (~10^9 shifts) — and fails for true streams.

## Approach 2: Optimal

Two heaps:

1. `addNum(x)`:
   1. Push `x` into `lo` (max-heap).
   2. Move `lo.top()` into `hi` — this guarantees every element of `lo` ≤ every element of `hi`.
   3. If `hi.size() > lo.size()`, move `hi.top()` back into `lo` — keeps `lo` the same size or one bigger.
2. `findMedian()`:
   1. If `lo.size() > hi.size()` return `lo.top()`.
   2. Else return `(lo.top() + hi.top()) / 2.0`.

## Dry Run

Second example: add 5, 15, 1, 3

| add | after push to lo | after lo→hi | after rebalance | lo (max-heap) | hi (min-heap) | median |
|---|---|---|---|---|---|---|
| 5 | lo {5} | lo {}, hi {5} | hi bigger → lo {5}, hi {} | {5} | {} | 5.0 |
| 15 | lo {15,5} | move 15 → hi {15} | sizes 1/1 ok | {5} | {15} | (5+15)/2 = 10.0 |
| 1 | lo {5,1} | move 5 → hi {5,15} | hi bigger → move 5 back | {5,1} | {15} | 5.0 |
| 3 | lo {5,3,1} | move 5 → hi {5,15} | sizes 2/2 ok | {3,1} | {5,15} | (3+5)/2 = 4.0 |

## Complexity

- **addNum: O(log n)** — a constant number of heap pushes/pops.
- **findMedian: O(1)** — just read the tops.
- **Space: O(n)** — all numbers are stored.

## Edge Cases

- One element → it's the median.
- Even count → must return a **double** average; `(a + b) / 2` with ints truncates (3 and 4 → 3, wrong).
- Negative numbers and duplicates — heaps handle them naturally.
- Sum of two large ints could overflow in other variants → compute in `double` / `long long`.

## Follow-ups & Interview Tips

- **All numbers in [0, 100]?** Keep a count array of 101 buckets; median by scanning counts — O(100).
- **99% of numbers in [0, 100]?** Buckets for the range + counters (or small heaps) for outliers.
- **Sliding Window Median** (LC 480): need deletions → `multiset` with a middle iterator, or two
  heaps with lazy deletion.
- State the two invariants clearly: *ordering* (max(lo) ≤ min(hi)) and *size* (|lo| − |hi| ∈ {0,1}).

## Related Problems

- [Sliding Window Median](https://leetcode.com/problems/sliding-window-median/)
- [IPO](https://leetcode.com/problems/ipo/)
- [Kth Largest Element in a Stream](https://leetcode.com/problems/kth-largest-element-in-a-stream/)
- [GFG – Find median in a stream](https://www.geeksforgeeks.org/problems/find-median-in-a-stream-1587115620/1)
