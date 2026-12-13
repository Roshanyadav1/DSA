---
title: "Count and Say problem"
number: 58
slug: 058-count-and-say-problem
level: Intermediate
difficulty: Medium
patterns: [simulation, run-length-encoding]
link: https://leetcode.com/problems/count-and-say/
---

## Problem

The count-and-say sequence starts with `"1"`. Each next term **reads aloud** the previous one: group
consecutive equal digits and write `count` followed by `digit` for each group. Given `n`, return the
`n`-th term.

- **Input:** an integer `n` (`1 ≤ n ≤ 30`).
- **Output:** the `n`-th term as a string.

## Example

```text
n = 1: "1"
n = 2: "11"        (one 1)
n = 3: "21"        (two 1s)
n = 4: "1211"      (one 2, one 1)
n = 5: "111221"    (one 1, one 2, two 1s)

Input:  n = 4
Output: "1211"
```

## Approach

**Intuition:** each step is just **run-length encoding** of the previous string. There's no formula,
so simulate `n - 1` times. Inside one step, a pointer `j` runs forward over the block of equal digits
starting at `i`; the block length is `j - i`.

1. `cur = "1"`.
2. Repeat `n - 1` times:
   1. `next = ""`, `i = 0`.
   2. While `i < |cur|`: move `j` from `i` while `cur[j] == cur[i]`; append `to_string(j - i)` and `cur[i]`; `i = j`.
   3. `cur = next`.
3. Return `cur`.

## Dry Run

Building term 5 from `cur = "1211"`

| i | block | j | count | appended | next |
|---|---|---|---|---|---|
| 0 | "1" | 1 | 1 | "11" | 11 |
| 1 | "2" | 2 | 1 | "12" | 1112 |
| 2 | "11" | 4 | 2 | "21" | **111221** |

## Complexity

- **Time:** O(Σ |term_k|). Term lengths grow by about 30% per step (Conway's constant ≈ 1.303), so
  this is roughly O(1.303ⁿ), fine for `n ≤ 30`.
- **Space:** O(|term_n|) for the current and next strings.

## Edge Cases

- `n = 1`: return `"1"` without any step.
- Counts never exceed 3 in this sequence, so each count is a single digit (but `to_string` is safe anyway).
- The terms only ever contain digits 1, 2 and 3.

## Tips & Tricks

- Recognize it as **run-length encoding applied repeatedly**.
- The `i`/`j` block-scanning loop is reusable for string compression (LeetCode 443).
- Append `count` **before** the digit; reversing them is the most common bug.
- Build into a fresh string each round; don't modify `cur` while reading it.

## Interview Follow-ups

- String compression in place (LeetCode 443): same block scan with a write pointer.
- Decode a run-length string back (`"3a2b"` to `"aaabb"`).
- Reverse problem: given a term, find the previous one (may be ambiguous in general RLE).
- Why do digits stay ≤ 3? (A run of four equal digits would require an impossible previous term.)
