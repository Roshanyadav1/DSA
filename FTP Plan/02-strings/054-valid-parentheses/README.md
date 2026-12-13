---
title: "Valid Parentheses"
number: 54
slug: 054-valid-parentheses
level: Intermediate
visualizer: valid-parentheses
related: dsa/10-stack-queue/problems/01-valid-parentheses
difficulty: Easy
patterns: [stack, matching]
link: https://leetcode.com/problems/valid-parentheses/
---

> 📖 Full deep-dive with more approaches: [Valid Parentheses](../../../dsa/10-stack-queue/problems/01-valid-parentheses/)

## Problem

Given a string containing only `(`, `)`, `{`, `}`, `[`, `]`, decide whether it is **valid**: every
opener is closed by the same type, in the correct (nested) order, and every closer has an opener.

- **Input:** a string `s` (`1 ≤ |s| ≤ 10⁴`).
- **Output:** `true` / `false`.

## Example

```text
Input:  s = "{[()]}"
Output: true

Input:  s = "([)]"
Output: false   (')' arrives while '[' is still the most recent open bracket)
```

## Approach

**Intuition:** the bracket that must close next is always the **most recently opened** one: last in,
first out, which is exactly a stack. Push openers; on a closer, the top of the stack must be its
partner.

Brute force: repeatedly delete `"()"`, `"[]"`, `"{}"` until nothing changes, O(n²).

1. If `|s|` is odd, return `false`.
2. For each `c`: if it's an opener, push it.
3. Otherwise: if the stack is empty or the top isn't `c`'s partner, return `false`; else pop.
4. Return `stack.empty()`.

## Dry Run

`s = "([)]"`

| i | c | action | stack |
|---|---|---|---|
| 0 | ( | push | `(` |
| 1 | [ | push | `( [` |
| 2 | ) | top is `[`, not `(` | **false** |

## Complexity

- **Time:** O(n), each character is pushed/popped at most once.
- **Space:** O(n), the stack can hold every character (`"(((("`).

## Edge Cases

- Odd length: `false` immediately.
- Starts with a closer (`")("`): empty stack, so `false`.
- Only openers (`"((("`): stack not empty at the end, so `false`.
- Interleaved types (`"([)]"`): type mismatch, so `false`.

## Tips & Tricks

- "Matching / nesting / most recent first" means a **stack**.
- Three checks to never forget: empty stack on a closer, wrong type, leftovers at the end.
- With a single bracket type you can replace the stack with a counter.
- Trick: push the **expected closer** instead of the opener, then just compare `c == top`.

## Interview Follow-ups

- Minimum additions to make it valid (LeetCode 921): count unmatched opens and closes.
- Longest valid parentheses substring (LeetCode 32): stack of indices or two-pass counters.
- Generate all valid combinations of `n` pairs (backtracking).
- Allow `*` as wildcard (LeetCode 678): track a min/max range of open count.
