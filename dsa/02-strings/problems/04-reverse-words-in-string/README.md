---
title: Reverse Words in a String
slug: reverse-words-in-string
difficulty: Medium
order: 4
patterns: [string, two-pointers, reversal]
companies: [Microsoft, Amazon, Apple, Bloomberg]
leetcode: https://leetcode.com/problems/reverse-words-in-a-string/
---

## Problem

Given a string `s`, reverse the **order of the words**. A word is a maximal run of non-space
characters. The result must have words separated by a **single** space, with no leading or
trailing spaces — even if the input has multiple spaces between or around words.

## Examples

```text
Input:  s = "the sky is blue"
Output: "blue is sky the"
```

```text
Input:  s = "  hello world  "
Output: "world hello"
Explanation: leading/trailing spaces are removed.
```

```text
Input:  s = "a good   example"
Output: "example good a"
Explanation: multiple spaces collapse to one.
```

## Constraints

- `1 ≤ s.length ≤ 10⁴`
- `s` contains English letters, digits and spaces `' '`.
- There is at least one word.

## Intuition

**Easy route:** split into words, then join them back in reverse order. `stringstream >>` skips
all whitespace for us.

**In-place route (O(1) extra in C++):** the same "reverse twice" trick as *Rotate Array*.
Reversing the whole string puts the words in the right order but each word is spelled backwards;
reversing each word fixes the spelling.

```
 "the sky is blue"
 reverse all     -> "eulb si yks eht"
 reverse each    -> "blue is sky the"
```

Then compact the spaces with a write pointer.

## Approach 1: Brute Force

Split with `stringstream` into `vector<string>`, iterate from the back appending words with single
spaces. O(n) time, **O(n)** extra space. This is clean and perfectly acceptable — present it first.

## Approach 2: Optimal

In-place with O(1) extra space:

1. `reverse(s.begin(), s.end())`.
2. Use a read pointer `i` and write pointer `w`. For each word found at `i`:
   1. If `w > 0`, write one space at `s[w++]`.
   2. Copy the word's characters to `s[w..]`, remembering where it started (`start = w`).
   3. Reverse `s[start..w)` to fix the spelling.
   4. Skip spaces after the word.
3. `s.resize(w)` to drop leftovers.

## Dry Run

`s = "  hello world  "` → after full reverse: `"  dlrow olleh  "`

| Step | i (read) | word found | w before | write | reverse word | s[0..w) after |
|---|---|---|---|---|---|---|
| 1 | 2 | "dlrow" | 0 | no space; copy "dlrow" | → "world" | "world" |
| 2 | 8 | "olleh" | 5 | space + "olleh" | → "hello" | "world hello" |
| 3 | end | — | 11 | — | — | resize(11) → **"world hello"** |

## Complexity

- **Time:** O(n) — every character is touched a constant number of times (reverse, copy, reverse).
- **Space:** O(1) extra for the in-place version (O(n) for the split version).

## Edge Cases

- Leading / trailing / repeated spaces.
- Single word (`"  hi "` → `"hi"`).
- Word made of digits — treated like any other word.

## Follow-ups & Interview Tips

- Ask whether the language's strings are mutable — in Java/Python in-place is impossible, in C++ it
  is the expected follow-up.
- **Reverse Words in a String II** (char array, single spaces guaranteed) → just the two reversals.
- **Reverse Words in a String III** (reverse each word, keep order) → only step 2's per-word reverse.
- Mention that `w` never overtakes `i`, so overwriting is safe.

## Related Problems

- [Reverse Words in a String III](https://leetcode.com/problems/reverse-words-in-a-string-iii/)
- [Rotate Array](../../../01-arrays/problems/05-rotate-array/)
- [Reverse String](https://leetcode.com/problems/reverse-string/)
- [Reverse words in a given string (GFG)](https://www.geeksforgeeks.org/problems/reverse-words-in-a-given-string5459/1)
