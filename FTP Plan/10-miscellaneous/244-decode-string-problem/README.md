---
title: "Decode String Problem"
number: 244
slug: 244-decode-string-problem
level: System Design & DSU
difficulty: Medium
patterns: [stack, strings, recursion]
link: https://leetcode.com/problems/decode-string/
---

## Problem

You are given an encoded string where `k[encoded]` means `encoded` repeated exactly `k` times (`k` is a positive integer, possibly multi-digit). Encodings can be **nested**. The input is always valid: brackets are balanced, and digits appear only as repeat counts. Return the decoded string.

## Example

```text
Input:  s = "3[a]2[bc]"
Output: "aaabcbc"
```

```text
Input:  s = "3[a2[c]]"
Output: "accaccacc"
```

```text
Input:  s = "2[abc]3[cd]ef"
Output: "abcabccdcdcdef"
```

## Approach

**Intuition:** Nested brackets mean we must **pause** the outer string while decoding the inner one, then resume. That is exactly what a stack does. On `[`, save "what I had built so far" and "how many times to repeat what comes next". On `]`, finish the inner piece, repeat it, and append it to the saved outer string.

There is no meaningfully different brute force. Recursion (`decode(i)` returns at `]`) is the equivalent alternative and uses the call stack instead.

1. `cur = ""` (the string being built at the current depth), `k = 0` (the number being read).
2. For each character `ch`:
   - digit: `k = k * 10 + (ch − '0')` (handles multi-digit counts like `12[a]`).
   - `[`: push `(cur, k)` onto the stack, then reset `cur = ""` and `k = 0`.
   - `]`: pop `(prev, times)`, then set `cur = prev + cur × times`.
   - letter: `cur += ch`.
3. Return `cur`.

## Dry Run

`s = "3[a2[c]]"`

| ch | action | stack (prev, k) | cur |
|----|--------|-----------------|-----|
| 3 | k = 3 | [] | "" |
| [ | push | [("",3)] | "" |
| a | append | [("",3)] | "a" |
| 2 | k = 2 | [("",3)] | "a" |
| [ | push | [("",3), ("a",2)] | "" |
| c | append | … | "c" |
| ] | pop ("a",2) | [("",3)] | "a" + "cc" = "acc" |
| ] | pop ("",3) | [] | "accaccacc" |

## Complexity

- **Time:** O(output length), because every output character is written a bounded number of times (once per nesting level it is copied through).
- **Space:** O(output length), for the saved partial strings on the stack plus the result.

## Edge Cases

- Multi-digit counts (`10[a]`): accumulate digits, do not take only one.
- Letters outside any bracket (`ef` at the end, or a leading `ab2[c]`).
- Deep nesting (`2[2[2[a]]]`).
- An input with no brackets at all is returned unchanged.

## Tips & Tricks

- Nested `k[...]` or `(...)` structures that must be evaluated from the inside out call for a **stack of saved states** (or recursion).
- Push the **context** (`cur`, `k`) on `[`, and combine on `]`. This is the same shape as *Basic Calculator*.
- Common mistakes: reading a single digit only, or forgetting to reset `k` after `[`.
- Build the repeated string with `reserve` or `append` in a loop to avoid quadratic concatenation.

## Interview Follow-ups

- Encode the string in the shortest form instead (LeetCode 471, interval DP).
- Return only the k-th character of the decoded string without building it (LeetCode 880).
- Support invalid input with error reporting.
- Number of Atoms (LeetCode 726): the same stack idea with counts and maps.
