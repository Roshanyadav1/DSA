---
title: Rotate Array
slug: rotate-array
difficulty: Medium
order: 5
patterns: [array, reversal, in-place]
companies: [Microsoft, Amazon, Bloomberg, Adobe]
leetcode: https://leetcode.com/problems/rotate-array/
visualizer: rotate-array
---

## Problem

Given an array `nums`, rotate it to the **right** by `k` steps, in place. Rotating right by 1 moves
the last element to the front and shifts everything else one position right.

## Examples

```text
Input:  nums = [1, 2, 3, 4, 5, 6, 7], k = 3
Output: [5, 6, 7, 1, 2, 3, 4]
Explanation: right 1 -> [7,1,2,3,4,5,6]; right 2 -> [6,7,1,2,3,4,5]; right 3 -> [5,6,7,1,2,3,4]
```

```text
Input:  nums = [-1, -100, 3, 99], k = 2
Output: [3, 99, -1, -100]
```

```text
Input:  nums = [1, 2], k = 5
Output: [2, 1]
Explanation: rotating by 5 is the same as rotating by 5 % 2 = 1.
```

## Constraints

- `1 ≤ nums.length ≤ 10⁵`
- `-2³¹ ≤ nums[i] ≤ 2³¹ - 1`
- `0 ≤ k ≤ 10⁵`

## Intuition

Rotating right by `k` means: the **last k** elements move to the front, and the **first n − k**
move to the back, each block keeping its internal order.

```
 [ 1 2 3 4 | 5 6 7 ]      A = first n-k,  B = last k
 want:  [ 5 6 7 | 1 2 3 4 ]   = B A
```

Reversal identity: reverse(A B) = rev(B) rev(A). Reversing each block again restores their
internal order → **B A**.

```
 reverse all      : [ 7 6 5 | 4 3 2 1 ]
 reverse first k  : [ 5 6 7 | 4 3 2 1 ]
 reverse the rest : [ 5 6 7 | 1 2 3 4 ]  done
```

Also note `k` can exceed `n`: rotating by `n` is a no-op, so use `k %= n`.

## Approach 1: Brute Force

Rotate by one, `k` times (save last, shift all right, put last at front): O(n · k) — up to 10¹⁰.

**Better but uses memory:** extra array `res[(i + k) % n] = nums[i]`, then copy back. O(n) time,
**O(n) space**. Good to mention as a stepping stone.

## Approach 2: Optimal

1. `k %= n`.
2. Reverse the whole array.
3. Reverse the first `k` elements.
4. Reverse the remaining `n − k` elements.

(Alternative O(1)-space method: **cyclic replacements** — move each element directly to
`(i + k) % n`, following cycles; there are `gcd(n, k)` cycles.)

## Dry Run

`nums = [1, 2, 3, 4, 5, 6, 7]`, `k = 3`

| Step | Operation | Range | Array after |
|---|---|---|---|
| 0 | `k %= 7` → 3 | — | [1, 2, 3, 4, 5, 6, 7] |
| 1 | reverse all | [0, 7) | [7, 6, 5, 4, 3, 2, 1] |
| 2 | reverse first k | [0, 3) | [5, 6, 7, 4, 3, 2, 1] |
| 3 | reverse rest | [3, 7) | [5, 6, 7, **1, 2, 3, 4**] |

## Complexity

- **Time:** O(n) — every element is swapped at most twice.
- **Space:** O(1) — swaps in place.

## Edge Cases

- `k = 0` or `k` a multiple of `n` → array unchanged (`k %= n` makes this 0).
- `k > n` → must take modulo, otherwise `begin() + k` is out of range.
- `n = 1` → nothing to do.

## Follow-ups & Interview Tips

- **Left rotation by k** = right rotation by `n − k`, or reverse first k, reverse rest, reverse all.
- Ask whether in-place is required; if not, the extra-array version is simpler to explain.
- Interviewers like you to *prove* the reversal trick — the "(AB)ᴿ = BᴿAᴿ" explanation does that.
- `std::rotate(nums.begin(), nums.begin() + n - k, nums.end())` exists — mention it, but implement manually.

## Related Problems

- [Rotate List](https://leetcode.com/problems/rotate-list/)
- [Reverse Words in a String](../../../02-strings/problems/04-reverse-words-in-string/)
- [Rotate Image](https://leetcode.com/problems/rotate-image/)
- [Rotate Array by d (GFG)](https://www.geeksforgeeks.org/problems/rotate-array-by-n-elements-1587115621/1)
