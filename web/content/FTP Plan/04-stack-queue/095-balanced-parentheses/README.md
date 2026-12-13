---
title: "Balanced parentheses"
number: 95
slug: 095-balanced-parentheses
level: Basic
visualizer: valid-parentheses
related: dsa/10-stack-queue/problems/01-valid-parentheses
difficulty: Easy
patterns: [stack, string, matching]
link: https://leetcode.com/problems/valid-parentheses/
---

> 📖 Full deep-dive with more approaches: [Valid Parentheses](../../../dsa/10-stack-queue/problems/01-valid-parentheses/)

## Problem

Given a string containing only `()[]{}`, return `true` if every opening bracket is closed by the
same type of bracket, in the correct order. Otherwise return `false`.

## Example

```text
Input: "{[()]}"   Output: true
Input: "([)]"     Output: false   ( '[' is closed by ')' )
```

## Approach

The **most recently opened** bracket must be the first one closed, which is exactly LIFO. So a
stack of pending openers is all we need.

Brute force: repeatedly delete adjacent pairs `()`, `[]`, `{}` until nothing changes. That is O(n²).

1. Scan characters left to right.
2. Opening bracket: push it.
3. Closing bracket: if the stack is empty or the top is not its matching opener, return `false`. Otherwise pop.
4. At the end, return `stack.empty()`. Leftover openers mean the string is unbalanced.

## Dry Run

`s = "{[()]}"`

| i | char | action | stack (bottom→top) |
|---|---|---|---|
| 0 | `{` | push | `{` |
| 1 | `[` | push | `{ [` |
| 2 | `(` | push | `{ [ (` |
| 3 | `)` | top `(` matches → pop | `{ [` |
| 4 | `]` | top `[` matches → pop | `{` |
| 5 | `}` | top `{` matches → pop | empty → **true** |

## Complexity

- **Time:** O(n), with a single pass and O(1) work per character.
- **Space:** O(n) in the worst case (all openers).

## Edge Cases

- Empty string → `true`.
- Odd length → always `false` (a quick early exit).
- Starts with a closer, e.g. `")("` → `false` (empty-stack check).
- Only openers, e.g. `"(("` → `false` (final empty check).

## Tips & Tricks

- "Match the most recent unmatched thing" means a stack.
- Two separate failure points: a *wrong/missing opener* during the scan, and *leftovers* at the end. Forgetting the second is the classic bug.
- For a single bracket type you only need a counter, not a stack.
- A small map `closer → opener` keeps the code tidy.

## Interview Follow-ups

- Minimum additions to make the string valid (LeetCode 921).
- Longest valid parentheses substring (LeetCode 32, stack of indices).
- Remove the minimum number of invalid parentheses (LeetCode 301, BFS).
- Strings with `*` wildcards (LeetCode 678).
