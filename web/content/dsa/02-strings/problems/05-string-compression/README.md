---
title: String Compression
slug: string-compression
difficulty: Medium
order: 5
patterns: [string, two-pointers, run-length-encoding]
companies: [Microsoft, Amazon, Goldman Sachs, Apple]
leetcode: https://leetcode.com/problems/string-compression/
---

## Problem

Given a character array `chars`, compress it **in place** with run-length encoding: for each group
of consecutive equal characters, write the character, followed by the group length **if the length
is greater than 1**. Lengths ≥ 10 are written as multiple characters (`12` → `'1','2'`). Return
the new length; only the first `newLength` slots matter. Use O(1) extra space.

## Examples

```text
Input:  chars = ['a','a','b','b','c','c','c']
Output: 6, chars = ['a','2','b','2','c','3']
```

```text
Input:  chars = ['a']
Output: 1, chars = ['a']
Explanation: a group of length 1 is written without a count.
```

```text
Input:  chars = ['a','b','b','b','b','b','b','b','b','b','b','b','b']
Output: 4, chars = ['a','b','1','2']
Explanation: 'a' once, then 'b' twelve times -> "ab12".
```

## Constraints

- `1 ≤ chars.length ≤ 2000`
- `chars[i]` is a lowercase/uppercase letter, digit or symbol.

## Intuition

Two pointers over the same array:

- **read** pointer `i` finds each run `[i, j)` of equal characters;
- **write** pointer `w` writes the compressed form.

The compressed form of a run is never longer than the run itself (`"aa"` → `"a2"`,
`"a"` → `"a"`, 12 chars → 3 chars), so `w` never overtakes `i` and we never overwrite unread data.

```
 read:   a a b b c c c
         [i-j)  run "aa"     -> write 'a','2'
 write:  a 2 b b c c c
             [i-j)  run "bb" -> write 'b','2'
 ...
 final:  a 2 b 2 c 3 | c      (new length 6)
```

## Approach 1: Brute Force

Build a separate `string out` (char + `to_string(count)`), then copy back into `chars`. O(n) time
but O(n) extra space — violates the constraint, though fine to mention first.

## Approach 2: Optimal

1. `w = 0`, `i = 0`.
2. While `i < n`:
   1. `j = i`; while `j < n` and `chars[j] == chars[i]` → `j++`. Run length = `j − i`.
   2. `chars[w++] = chars[i]`.
   3. If length > 1: for each digit of `to_string(length)` → `chars[w++] = digit`.
   4. `i = j`.
3. Return `w`.

## Dry Run

`chars = [a, a, b, b, c, c, c]`

| Step | i | j (end of run) | run | written | w after | chars[0..w) |
|---|---|---|---|---|---|---|
| 1 | 0 | 2 | "aa" (2) | a, 2 | 2 | a2 |
| 2 | 2 | 4 | "bb" (2) | b, 2 | 4 | a2b2 |
| 3 | 4 | 7 | "ccc" (3) | c, 3 | 6 | a2b2c3 |
| end | 7 | — | — | — | **6** | a2b2c3 |

## Complexity

- **Time:** O(n) — `j` scans each character once; digits per run are O(log run) ≤ run length.
- **Space:** O(1) extra (the `to_string` of a count ≤ 2000 is at most 4 chars).

## Edge Cases

- Single character → length 1, no count.
- Runs of length ≥ 10 → multiple digit chars.
- All distinct characters → unchanged, return `n`.
- Same character appearing in separate runs (`"aabaa"`) → `"a2ba2"`, not merged.

## Follow-ups & Interview Tips

- Explain *why* in-place is safe (`w ≤ i` invariant) — interviewers look for this.
- **Decompression** (Decode String, "a2b3" → "aabbb") is a common pair question.
- The GFG/Cracking-the-Coding-Interview variant asks to return the original string if compression
  doesn't make it shorter.
- Don't use `chars.erase`/`insert` — each is O(n), making the whole thing O(n²).

## Related Problems

- [Count and Say](https://leetcode.com/problems/count-and-say/)
- [Decode String](https://leetcode.com/problems/decode-string/)
- [Encode and Decode Strings](https://leetcode.com/problems/encode-and-decode-strings/)
- [Run Length Encoding (GFG)](https://www.geeksforgeeks.org/problems/run-length-encoding/1)
