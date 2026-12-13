---
title: "Largest Number formed from Array"
number: 231
slug: 231-largest-number-formed-from-array
level: Greedy & Scheduling
difficulty: Medium
patterns: [greedy, custom-sort, strings]
link: https://leetcode.com/problems/largest-number/
---

## Problem

Given an array of non-negative integers `nums`, arrange them so that, when concatenated, they form the **largest possible number**. Return it as a string, because it may not fit in any integer type.

## Example

```text
Input:  nums = [3, 30, 34, 5, 9]
Output: "9534330"
```

```text
Input:  nums = [10, 2]
Output: "210"
```

```text
Input:  nums = [0, 0]
Output: "0"          (not "00")
```

## Approach

**Intuition:** Sorting by numeric value fails (`30 > 3`, yet `"3"+"30"` = 330 beats `"30"+"3"` = 303). Sorting by plain string order also fails, because `"30" < "34"` says nothing about how each one glues to `"3"`. The right question for any pair is: **which order of the two makes the bigger string?** Put `a` before `b` if `a + b > b + a`. This comparison is transitive, so sorting with it gives a global order in which no adjacent swap can improve the result. That makes the result optimal.

Brute force: try all `n!` permutations and keep the maximum, at O(n! · n).

1. Convert every number to a string.
2. Sort with the comparator `a + b > b + a`.
3. If the first string is `"0"`, then every number is zero, so return `"0"`.
4. Concatenate all strings and return the result.

## Dry Run

`[3, 30, 34, 5, 9]` as strings. Key comparisons:

| a | b | a+b | b+a | Order |
|---|---|-----|-----|-------|
| 9 | 5 | 95 | 59 | 9 first |
| 5 | 34 | 534 | 345 | 5 first |
| 34 | 3 | 343 | 334 | 34 first |
| 3 | 30 | 330 | 303 | 3 first |

Sorted: `9, 5, 34, 3, 30` → `"9534330"`.

## Complexity

- **Time:** O(n log n · k), where k is the max digit count, because each comparison builds two strings of length ≤ 2k.
- **Space:** O(n · k) for the string copies and the answer.

## Edge Cases

- All zeros, e.g. `[0, 0, 0]`: return `"0"`, not `"000"`.
- A single element: return it as a string.
- Numbers sharing a prefix (`121` vs `12`): `12112` vs `12121`, so `12` goes first. The comparator handles this.
- Very large n: the answer length can reach 10^5 characters, which is fine as a string.

## Tips & Tricks

- "Arrange to form the largest or smallest concatenation" calls for a custom comparator `a+b` vs `b+a`.
- Remember the counterexample `3` vs `30`. It shows why neither numeric nor plain lexicographic order works.
- Common mistake: forgetting the leading-zero check.
- In C++, the comparator must be a strict weak ordering. Use `>` (not `>=`) to avoid undefined behaviour in `sort`.

## Interview Follow-ups

- Form the **smallest** number instead (flip the comparator and strip leading zeros).
- Prove the comparator is transitive (compare `a·10^|b| + b` against `b·10^|a| + a`).
- Largest number divisible by 3 from the given digits (LeetCode 1363).
- Create the maximum number from two arrays while keeping their relative order (LeetCode 321).
