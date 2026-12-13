---
title: "Remove duplicates from a string"
number: 44
slug: 044-remove-duplicates-from-a-string
level: Basic
difficulty: Easy
patterns: [hashing, seen-set]
link: https://www.geeksforgeeks.org/remove-duplicates-from-a-given-string/
---

## Problem

Given a string `s`, remove every repeated character so that each character appears only once, keeping
the **first occurrence** of each and preserving the original order.

- **Input:** a string `s` (ASCII).
- **Output:** the de-duplicated string.

## Example

```text
Input:  s = "geeksforgeeks"
Output: "geksfor"

Input:  s = "programming"
Output: "progamin"
```

## Approach

**Intuition:** while scanning left to right, the first time you see a character is the occurrence you
keep. All you need to remember is "have I seen this character before?", which is a fixed-size
`bool seen[256]` for ASCII. Writing kept characters to a `write` index lets you do it in place.

Brute force: for each character, scan everything before it to see if it already appeared, O(n²).

Optimal (seen-array + write pointer):

1. `bool seen[256] = {false}`, `write = 0`.
2. For each read index `i`: if `!seen[s[i]]`, mark it and copy `s[write++] = s[i]`.
3. Resize `s` to `write`.

## Dry Run

`s = "abcab"`

| i | s[i] | seen before? | action | write | prefix kept |
|---|---|---|---|---|---|
| 0 | a | no | keep | 1 | `a` |
| 1 | b | no | keep | 2 | `ab` |
| 2 | c | no | keep | 3 | `abc` |
| 3 | a | yes | skip | 3 | `abc` |
| 4 | b | yes | skip | 3 | `abc` |

Result: `"abc"`.

## Complexity

- **Time:** O(n), with an O(1) lookup per character.
- **Space:** O(1), since the `seen` table is a fixed 256 entries regardless of `n` (O(k) for alphabet size k).

## Edge Cases

- Empty string stays empty.
- All characters identical (`"aaaa"`) gives `"a"`.
- Case-sensitive by default: `'A'` and `'a'` are different characters.
- Spaces count as characters too (`"a a"` gives `"a "`).

## Tips & Tricks

- "Keep first occurrence, preserve order" means a **seen set** plus a single pass.
- Index the table with `(unsigned char)c`, because a negative `char` index is out of bounds.
- `sort` + `unique` also removes duplicates, but it **destroys the order**; mention why you didn't use it.
- The read/write two-pointer trick is the same one used for "remove duplicates from sorted array".

## Interview Follow-ups

- Remove only **adjacent** duplicates (stack-based, LeetCode 1047).
- Smallest subsequence of distinct characters in lexicographic order (LeetCode 316, monotonic stack).
- Keep the **last** occurrence instead (scan from the right, or record last indices first).
- Unicode input: switch to `unordered_set<char32_t>`.
