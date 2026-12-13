---
title: "Stock span problem"
number: 97
slug: 097-stock-span-problem
level: Basic
visualizer: stock-span
difficulty: Medium
patterns: [monotonic-stack, array]
link: https://leetcode.com/problems/online-stock-span/
---

## Problem

Given daily stock prices, the **span** of day `i` is the number of consecutive days ending at day
`i` (going backwards, including day `i`) on which the price was `<= price[i]`. Return the span for
every day.

Input: array `price`. Output: array `span`.

## Example

```text
Input:  [100, 80, 60, 70, 60, 75, 85]
Output: [1,   1,  1,  2,  1,  4,  6]
```

Day 5 (75): going back, 60, 70, 60 are all `<= 75`, but 80 is not, so the span is 4.

## Approach

The span stops at the **previous greater** day. So `span[i] = i - prevGreater(i)`, or `i + 1` if
there is none. This is the mirror image of next greater element (#96).

Keep a stack of *indices* whose prices are strictly decreasing. For day `i`, pop every day with a
price `<= price[i]`. Those days can never be the "previous greater" for any future day, because
day `i` is later and at least as high.

Brute force: for each day walk backwards while prices are `<=`. That is O(n²) (an increasing array is the worst case).

1. Empty stack of indices.
2. For each `i`: pop while `price[top] <= price[i]`.
3. `span[i] = empty ? i + 1 : i - top`.
4. Push `i`.

## Dry Run

| i | price | popped indices | stack after (indices) | span |
|---|---|---|---|---|
| 0 | 100 | – | [0] | 1 |
| 1 | 80 | – | [0, 1] | 1 |
| 2 | 60 | – | [0, 1, 2] | 1 |
| 3 | 70 | 2 | [0, 1, 3] | 3 - 1 = 2 |
| 4 | 60 | – | [0, 1, 3, 4] | 1 |
| 5 | 75 | 4, 3 | [0, 1, 5] | 5 - 1 = 4 |
| 6 | 85 | 5, 1 | [0, 6] | 6 - 0 = 6 |

## Complexity

- **Time:** O(n), since every index is pushed and popped at most once.
- **Space:** O(n) for the stack in the worst case (decreasing prices).

## Edge Cases

- Increasing prices → spans `1, 2, 3, …` (the stack empties every time).
- Decreasing prices → all spans are 1.
- Equal prices count toward the span (`<=`), so pop on equality.
- A single day → `[1]`.

## Tips & Tricks

- "How many consecutive previous days were <= today" means distance to the **previous greater**, which calls for a monotonic stack.
- Store **indices** (or `(price, span)` pairs) so you can compute distances.
- Online version (LeetCode 901): store `(price, span)` pairs and add the popped spans to today's span.
- Common mistake: popping only `<` instead of `<=`, which undercounts on equal prices.

## Interview Follow-ups

- Online stock span as a class with `next(price)` (LeetCode 901).
- Daily temperatures (next warmer day distance).
- Largest rectangle in histogram (#101) uses previous and next smaller bars together.
- Count subarrays where `a[i]` is the maximum (previous greater × next greater).
