---
title: Next Greater Element I
slug: next-greater-element
difficulty: Easy
order: 2
patterns: [monotonic-stack, hashing, array]
companies: [Amazon, Microsoft, Flipkart, Bloomberg]
leetcode: https://leetcode.com/problems/next-greater-element-i/
visualizer: next-greater-element
---

## Problem

The **next greater element** of a value `x` in an array is the first value to the **right** of `x`
that is strictly larger than `x`. If none exists, it is `-1`.

You get two arrays of distinct integers, `nums1` and `nums2`, where `nums1` is a subset of `nums2`.
For each `nums1[i]`, find its position in `nums2` and report the next greater element **in `nums2`**.

(GFG's classic version simply asks for the NGE of every element of one array —
see https://www.geeksforgeeks.org/problems/next-larger-element-1587115620/1 — the core is identical.)

## Examples

```text
Input:  nums1 = [4,1,2], nums2 = [1,3,4,2]
Output: [-1,3,-1]
Explanation: 4 -> nothing bigger to its right in nums2 -> -1
             1 -> next bigger is 3
             2 -> it is the last element -> -1
```

```text
Input:  nums1 = [2,4], nums2 = [1,2,3,4]
Output: [3,-1]
Explanation: 2 -> 3; 4 is the last element -> -1
```

## Constraints

- `1 <= nums1.length <= nums2.length <= 1000`
- `0 <= nums1[i], nums2[i] <= 10^4`
- All integers in `nums1` and `nums2` are unique; every `nums1[i]` appears in `nums2`.

## Intuition

For each element we want the **nearest** element to the right that is **greater**. "Nearest
greater/smaller" is the textbook trigger for a **monotonic stack**.

Picture walking left to right through `nums2` and keeping a stack of elements that are still
"waiting" for something bigger. These waiting elements are always in **decreasing** order (if a
smaller one were below a bigger one, the bigger one would already have answered it). When a new
value `x` arrives, every waiting element smaller than `x` has just found its answer: `x`.

```text
nums2 = [1, 3, 4, 2]
          1 waits
             3 arrives -> 1 gets 3; 3 waits
                4 arrives -> 3 gets 4; 4 waits
                   2 arrives -> 2 < 4, both wait
end: 4 and 2 never got an answer -> -1
```

Because `nums1` only asks about some values, store the answers in a hashmap `value → NGE`.

## Approach 1: Brute Force

For each `nums1[i]`, find it in `nums2`, then scan right until a larger value appears.

- **Time O(m · n)** where m = |nums1|, n = |nums2|. **Space O(1)** extra.

## Approach 2: Optimal

1. Create an empty stack and an empty hashmap `nge`.
2. For each `x` in `nums2` (left → right):
   1. While the stack is non-empty and `top < x`: set `nge[top] = x` and pop.
   2. Push `x`.
3. Everything still on the stack has no greater element: `nge[v] = -1`.
4. Build the answer: `ans[i] = nge[nums1[i]]`.

## Dry Run

Example 1: `nums2 = [1,3,4,2]`

| step | x | pops (nge assigned) | stack after (bottom→top) |
|---|---|---|---|
| 1 | 1 | — | `1` |
| 2 | 3 | 1 → 3 | `3` |
| 3 | 4 | 3 → 4 | `4` |
| 4 | 2 | — (2 < 4) | `4 2` |
| end | | 4 → -1, 2 → -1 | *(empty)* |

`nge = {1:3, 3:4, 4:-1, 2:-1}` → for `nums1 = [4,1,2]` the answer is `[-1, 3, -1]`.

## Complexity

- **Time: O(n + m)** — every element of `nums2` is pushed once and popped at most once; each lookup
  for `nums1` is O(1) average.
- **Space: O(n)** — stack + hashmap.

## Edge Cases

- Strictly decreasing `nums2` (`[5,4,3]`) → nothing is ever popped, all answers `-1`.
- Strictly increasing `nums2` → every element is popped by the very next one.
- `nums1` contains the last element of `nums2` → always `-1`.
- Single element arrays → `[-1]`.

## Follow-ups & Interview Tips

- **Next Greater Element II** (circular array): loop `i` from `0` to `2n-1`, use `nums[i % n]`, and
  only push indices during the first pass.
- **Next smaller / previous greater**: flip the comparison or the scan direction (see topic README table).
- If values can repeat, store **indices** in the stack and write answers to `ans[index]` instead of a map.
- Tell the interviewer the amortized argument: "The while loop looks nested, but across the whole
  run it pops at most n times."

## Related Problems

- [Next Greater Element II](https://leetcode.com/problems/next-greater-element-ii/)
- [Daily Temperatures](https://leetcode.com/problems/daily-temperatures/)
- [Online Stock Span](https://leetcode.com/problems/online-stock-span/)
- [Largest Rectangle in Histogram](https://leetcode.com/problems/largest-rectangle-in-histogram/)
- [GFG – Next Larger Element](https://www.geeksforgeeks.org/problems/next-larger-element-1587115620/1)
