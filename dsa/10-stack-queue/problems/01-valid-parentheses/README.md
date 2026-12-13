---
title: Valid Parentheses
slug: valid-parentheses
difficulty: Easy
order: 1
patterns: [stack, string, matching]
companies: [Amazon, Google, Meta, Microsoft, Bloomberg]
leetcode: https://leetcode.com/problems/valid-parentheses/
visualizer: valid-parentheses
---

## Problem

You are given a string made only of the characters `(`, `)`, `{`, `}`, `[` and `]`.
Decide whether it is **valid**:

1. Every opening bracket is closed by a bracket of the **same type**.
2. Brackets are closed in the **correct order** (the most recently opened must close first).
3. Every closing bracket has a matching opening bracket before it.

## Examples

```text
Input:  s = "()[]{}"
Output: true
Explanation: Three independent pairs, each closed correctly.
```

```text
Input:  s = "{[()]}"
Output: true
Explanation: Properly nested: ( closes first, then [, then {.
```

```text
Input:  s = "([)]"
Output: false
Explanation: '[' was opened after '(' so it must close before ')'. Here ')' arrives while '[' is still open.
```

## Constraints

- `1 <= s.length <= 10^4`
- `s` consists only of `()[]{}`.

## Intuition

Read the string left to right. When you meet a closer, the only opener it can legally match is the
**most recently opened one that is still unmatched**. "Most recent first" is exactly LIFO → a stack.

```text
s = "{ [ ( ) ] }"
       push {  push [  push (  ) pops (  ] pops [  } pops {
stack:  {       { [     { [ (   { [       {         (empty) -> valid
```

Clues in the statement: "closed in the correct order", "nested" → stack.

## Approach 1: Brute Force

Repeatedly delete adjacent pairs `"()"`, `"[]"`, `"{}"` from the string until nothing changes.
If the string becomes empty it was valid.

- Each pass is O(n) and we may need O(n) passes (e.g. `"((((...))))"` removes one pair per pass).
- **Time O(n^2)**, **Space O(n)** for the rebuilt strings.

## Approach 2: Optimal

Use a stack of characters.

1. If the length is odd, return `false` immediately (pairs need an even count).
2. For each character `c`:
   1. If `c` is an opener, push it.
   2. Otherwise (`c` is a closer): if the stack is empty → `false` (nothing to close).
   3. Pop the top; if it is not the matching opener of `c` → `false`.
3. After the loop, return `stack.empty()` — leftover openers mean something never closed.

A neat trick: push the **expected closer** instead of the opener (`(` pushes `)`), so the check
becomes `top == c`.

## Dry Run

Example: `s = "{[()]}"`

| i | c | action | stack after (bottom→top) |
|---|---|---|---|
| 0 | `{` | opener → push | `{` |
| 1 | `[` | opener → push | `{ [` |
| 2 | `(` | opener → push | `{ [ (` |
| 3 | `)` | top `(` matches → pop | `{ [` |
| 4 | `]` | top `[` matches → pop | `{` |
| 5 | `}` | top `{` matches → pop | *(empty)* |
| end | | stack empty → **true** | |

Counter-example `"([)]"`: after `(`,`[` the stack is `( [`; then `)` sees top `[` → mismatch → **false**.

## Complexity

- **Time: O(n)** — each character is pushed and popped at most once.
- **Space: O(n)** — worst case all openers, e.g. `"(((((("`.

## Edge Cases

- Starts with a closer: `")("` → stack empty on first char → `false`.
- Only openers: `"(("` → loop finishes with non-empty stack → `false`.
- Odd length → `false` immediately.
- Single pair of each type: `"()"`, `"[]"`, `"{}"` → `true`.
- Interleaved types `"([)]"` → `false` (count alone is not enough!).

## Follow-ups & Interview Tips

- *Why not just count?* Counting works for one bracket type only; with three types the **order**
  matters (`"([)]"` has balanced counts but is invalid).
- *Only one type of bracket?* Replace the stack with an integer counter → O(1) space.
- *Minimum insertions/removals to make it valid?* (LC 921, LC 1249) — same scan, track unmatched.
- *Longest valid substring?* (LC 32) — stack of indices.
- Mention you check `empty()` before `top()` — a classic source of crashes.

## Related Problems

- [Generate Parentheses](https://leetcode.com/problems/generate-parentheses/)
- [Longest Valid Parentheses](https://leetcode.com/problems/longest-valid-parentheses/)
- [Minimum Remove to Make Valid Parentheses](https://leetcode.com/problems/minimum-remove-to-make-valid-parentheses/)
- [Minimum Add to Make Parentheses Valid](https://leetcode.com/problems/minimum-add-to-make-parentheses-valid/)
- [Remove All Adjacent Duplicates In String](https://leetcode.com/problems/remove-all-adjacent-duplicates-in-string/)
