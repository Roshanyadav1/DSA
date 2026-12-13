---
title: Sort Colors
slug: sort-colors
difficulty: Medium
order: 5
patterns: [sorting, two-pointers, dutch-national-flag, partition]
companies: [Microsoft, Amazon, Meta, Adobe, Apple]
leetcode: https://leetcode.com/problems/sort-colors/
visualizer: dutch-national-flag
---

## Problem

`nums` contains only `0` (red), `1` (white) and `2` (blue). Sort it **in place** so that all 0s come
first, then 1s, then 2s — **without** using the library sort. Bonus: do it in **one pass** with
O(1) extra space.

## Examples

```text
Input:  nums = [2,0,2,1,1,0]
Output: [0,0,1,1,2,2]
```

```text
Input:  nums = [2,0,1]
Output: [0,1,2]
```

```text
Input:  nums = [1]
Output: [1]
```

## Constraints

- `1 <= nums.length <= 300`
- `nums[i]` is `0`, `1`, or `2`.

## Intuition

Only **three distinct values** → we don't need a general O(n log n) sort.

- Two passes: count 0s, 1s, 2s (counting sort) and rewrite — O(n), but two passes.
- One pass: **3-way partition** (Dijkstra's **Dutch National Flag**) with three pointers that
  maintain four regions:

```text
 0        low       mid        high       n-1
 [ 0 0 0 | 1 1 1 | ? ? ? ? ? | 2 2 2 ]
   zeros   ones    unknown     twos
```

Look at `nums[mid]` (the first unknown):
- `0` → swap into the zeros region: `swap(nums[low], nums[mid])`, `low++`, `mid++`.
- `1` → already in the right region: `mid++`.
- `2` → swap into the twos region: `swap(nums[mid], nums[high])`, `high--` (**don't** move `mid` —
  the element swapped in from `high` is unknown and must be examined).

## Approach 1: Brute Force

Counting sort: count each colour, then overwrite the array: `c0` zeros, `c1` ones, `c2` twos.
(Or simply call `sort` — not allowed here.)

- Time: **O(n)** — two passes.
- Space: **O(1)** (3 counters).

## Approach 2: Optimal

Dutch National Flag, one pass:

1. `low = 0`, `mid = 0`, `high = n − 1`.
2. While `mid <= high`:
   - `nums[mid] == 0` → `swap(nums[low++], nums[mid++])`.
   - `nums[mid] == 1` → `mid++`.
   - `nums[mid] == 2` → `swap(nums[mid], nums[high--])`.
3. Done — the unknown region is empty.

Why can `mid` advance after swapping with `low`? Everything in `[low, mid)` is a 1 (or `low == mid`),
so the element that comes back to `mid` is already known.

## Dry Run

`nums = [2,0,2,1,1,0]`

| step | low | mid | high | nums[mid] | action | array after |
|---|---|---|---|---|---|---|
| 1 | 0 | 0 | 5 | 2 | swap mid↔high, high-- | [0,0,2,1,1,2] |
| 2 | 0 | 0 | 4 | 0 | swap low↔mid, low++, mid++ | [0,0,2,1,1,2] |
| 3 | 1 | 1 | 4 | 0 | swap low↔mid, low++, mid++ | [0,0,2,1,1,2] |
| 4 | 2 | 2 | 4 | 2 | swap mid↔high, high-- | [0,0,1,1,2,2] |
| 5 | 2 | 2 | 3 | 1 | mid++ | [0,0,1,1,2,2] |
| 6 | 2 | 3 | 3 | 1 | mid++ | [0,0,1,1,2,2] |
| end | 2 | 4 | 3 | – | mid > high → stop | **[0,0,1,1,2,2]** |

## Complexity

- **Time: O(n)** — each step either advances `mid` or shrinks `high`; at most n steps.
- **Space: O(1)** — three indices.

## Edge Cases

- Single element.
- All the same colour (all 0s, all 1s, all 2s).
- Already sorted / reverse sorted (`[2,2,1,1,0,0]`).
- Missing a colour entirely (e.g., only 0s and 2s).

## Follow-ups & Interview Tips

- The classic bug: incrementing `mid` after swapping with `high`. Explain why it's wrong.
- This 3-way partition is how quick sort handles **many duplicates** efficiently
  (partition into `< pivot`, `== pivot`, `> pivot`).
- *k colours?* Counting sort O(n + k), or recursive partitioning O(n log k)
  ([Sort Colors II, LintCode](https://www.lintcode.com/problem/143/)).
- Related trick: [Move Zeroes](https://leetcode.com/problems/move-zeroes/) is a 2-way partition.

## Related Problems

- [Move Zeroes](https://leetcode.com/problems/move-zeroes/)
- [Sort Array By Parity](https://leetcode.com/problems/sort-array-by-parity/)
- [Wiggle Sort II](https://leetcode.com/problems/wiggle-sort-ii/)
- [Quick Sort](../04-quick-sort/)
- [Sort an array of 0s, 1s and 2s (GFG)](https://www.geeksforgeeks.org/problems/sort-an-array-of-0s-1s-and-2s4231/1)
