---
title: "Median from Data Stream"
number: 230
slug: 230-median-from-data-stream
level: Hashing & Trie
related: dsa/13-heaps/problems/04-find-median-from-data-stream
difficulty: Hard
patterns: [two-heaps, design, streaming]
link: https://leetcode.com/problems/find-median-from-data-stream/
---

> 📖 Full deep-dive with more approaches: [Find Median from Data Stream](../../../dsa/13-heaps/problems/04-find-median-from-data-stream/)

## Problem

Design a `MedianFinder`:

- `addNum(num)`: add an integer from the stream.
- `findMedian()`: return the median of everything added so far. With an even count, this is the average of the two middle values.

## Example

```text
Input:
  ["MedianFinder","addNum","addNum","findMedian","addNum","findMedian"]
  [[],            [1],     [2],     [],          [3],     []]
Output:
  [null,          null,    null,    1.5,         null,    2.0]
```

## Approach

**Intuition:** The median only depends on the **boundary** between the smaller half and the larger half. Keep the smaller half in a **max-heap** `lo` and the larger half in a **min-heap** `hi`. Their tops are the two middle candidates, available in O(1). Each insert only has to restore balance, which costs O(log n).

Brute force: keep a sorted vector and insert with binary search plus a shift. That is O(n) per add and O(1) per median.

1. Push `num` into `lo`, then move `lo.top()` into `hi`. This guarantees `max(lo) ≤ min(hi)`.
2. If `hi.size() > lo.size()`, move `hi.top()` back into `lo`. Now `lo` has the same size as `hi` or one more.
3. `findMedian`: if `lo` is bigger, return `lo.top()`. Otherwise return `(lo.top() + hi.top()) / 2.0`.

## Dry Run

| Add | lo (max-heap) | hi (min-heap) | Median |
|-----|---------------|---------------|--------|
| 1 | [1] | [] | 1 |
| 2 | [1] | [2] | 1.5 |
| 3 | [2, 1] | [3] | 2 |

(Adding 3: push to lo → move 3 to hi → hi is bigger, so move its top (2) back to lo.)

## Complexity

- **Time:** `addNum` is O(log n), because it does a constant number of heap push/pop operations. `findMedian` is O(1), because it only reads the heap tops.
- **Space:** O(n), since every number is stored once.

## Edge Cases

- A single element: the median is that element.
- Negative numbers and duplicates work unchanged.
- Large values: add as `double` (or `long long`) to avoid `int` overflow in `lo.top() + hi.top()`.
- `findMedian` before any `addNum` is undefined. State the assumption.

## Tips & Tricks

- "Running median" or "median of a stream" means **two heaps**. This is a classic pattern.
- Remember "push into lo, pass to hi, rebalance". This three-line routine never breaks the invariant.
- Common mistake: integer division in the even case. Divide by `2.0`.
- Fix one convention: `lo` holds the extra element when the count is odd.

## Interview Follow-ups

- All numbers are in `[0, 100]`: use a counting array, making the median O(100).
- 99% of numbers are in `[0, 100]`: use counting plus two overflow counters.
- **Sliding window median** (LeetCode 480): needs deletion, so use two multisets or lazy-deletion heaps.
- Find any percentile, not just the median (resize the heaps by ratio).
