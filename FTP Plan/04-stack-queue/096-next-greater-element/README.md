---
title: "Next greater element"
number: 96
slug: 096-next-greater-element
level: Basic
visualizer: next-greater-element
related: dsa/10-stack-queue/problems/02-next-greater-element
difficulty: Medium
patterns: [monotonic-stack, array]
link: https://www.geeksforgeeks.org/problems/next-larger-element-1587115620/1
---

> 📖 Full deep-dive with more approaches: [Next Greater Element I](../../../dsa/10-stack-queue/problems/02-next-greater-element/)

## Problem

Given an array `a` of `n` integers, for each element find the first element **to its right** that
is strictly greater. Output `-1` if there is none.

Input: array `a`. Output: array `res` of size `n`.

## Example

```text
Input:  [4, 5, 2, 25]     Output: [5, 25, 25, -1]
Input:  [13, 7, 6, 12]    Output: [-1, 12, 12, -1]
```

## Approach

Scan from the right and keep a stack of "candidates" that could still be someone's next greater
element. When we reach `a[i]`, any candidate `<= a[i]` is useless forever, because `a[i]` is closer
to every element on its left and at least as big. Pop those. The top that remains is the answer
for `a[i]`. Then push `a[i]`. The stack stays strictly decreasing from bottom to top (monotonic).

Brute force: for each `i`, scan right until a bigger value appears. That is O(n²).

1. `res` filled with `-1`, empty stack.
2. For `i = n-1` down to `0`:
   - pop while `st.top() <= a[i]`
   - if the stack is non-empty, `res[i] = st.top()`
   - push `a[i]`

## Dry Run

`a = [4, 5, 2, 25]`

| i | a[i] | popped | stack after (bottom→top) | res[i] |
|---|---|---|---|---|
| 3 | 25 | – | [25] | -1 |
| 2 | 2 | – | [25, 2] | 25 |
| 1 | 5 | 2 | [25, 5] | 25 |
| 0 | 4 | – | [25, 5, 4] | 5 |

## Complexity

- **Time:** O(n), since each element is pushed once and popped at most once.
- **Space:** O(n) for the stack and the result.

## Edge Cases

- Strictly decreasing array → every answer is `-1`.
- Strictly increasing array → each answer is the next element.
- Duplicates: `<=` pops equal values, because we need *strictly* greater.
- A single element → `[-1]`.

## Tips & Tricks

- "Next/previous greater/smaller" is the trigger for a **monotonic stack**.
- Right-to-left scan with values on the stack is the simplest form. Left-to-right with *indices* also works (pop and fill `res[top]` when a bigger value arrives).
- Next greater means pop `<=`, keeping a decreasing stack. Next smaller means pop `>=`, keeping an increasing stack.
- Each element is pushed and popped once, so it is O(n) even though there is a nested `while`.

## Interview Follow-ups

- Circular array (LeetCode 503): iterate `2n` times using `i % n`.
- Next greater for a subset of queries (LeetCode 496): stack + hashmap.
- Daily temperatures (LeetCode 739): return the *distance* instead of the value.
- Previous greater element, which leads into the stock span problem (#97).
