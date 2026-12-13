---
title: "Substring with concatenation of all words"
number: 56
slug: 056-substring-with-concatenation-of-all-words
level: Intermediate
difficulty: Hard
patterns: [sliding-window, hashing]
link: https://leetcode.com/problems/substring-with-concatenation-of-all-words/
---

## Problem

Given a string `s` and an array `words` where **all words have the same length** `w`, return every
starting index in `s` of a substring that is a concatenation of **all** the words, each used exactly
once, in any order.

- **Input:** `s` (`|s| ≤ 10⁴`), `words` (`1 ≤ m ≤ 5000`, `1 ≤ w ≤ 30`, may contain duplicates).
- **Output:** the list of starting indices (any order).

## Example

```text
Input:  s = "barfoothefoobarman", words = ["foo","bar"]
Output: [0, 9]      ("barfoo" at 0, "foobar" at 9)

Input:  s = "barfoofoobarthefoobarman", words = ["bar","foo","the"]
Output: [6, 9, 12]
```

## Approach

**Intuition:** because all words have length `w`, any valid substring is a sequence of `m` **word-sized
chunks**. If we only ever cut `s` at positions `offset, offset + w, offset + 2w, ...`, the problem
becomes a classic sliding window over **words** instead of characters. There are only `w` different
offsets (`0..w-1`), so we run `w` windows.

Brute force: for each start `i`, cut `m` chunks and compare counts with a map, O(n · m · w).

Optimal (`w` sliding windows over chunks):

1. `target` = word counts. Total length `L = m · w`.
2. For each `offset` in `0..w-1`: `l = offset`, `count = 0`, `window = {}`.
3. For `r = offset; r + w <= n; r += w`, let `word = s.substr(r, w)`:
   - If `word` is not in `target`: clear the window, `count = 0`, `l = r + w`.
   - Else add it (`window[word]++`, `count++`); while `window[word] > target[word]`, remove the
     chunk at `l` (`window[s.substr(l,w)]--`, `count--`, `l += w`).
   - If `count == m`, record `l`, then drop the chunk at `l` to keep sliding.

## Dry Run

`s = "barfoothefoobarman"`, `words = ["foo","bar"]`, `w = 3`, offset 0 shown

| r | chunk | action | window | l | record |
|---|---|---|---|---|---|
| 0 | bar | add | bar | 0 | |
| 3 | foo | add, count = 2 | bar, foo | 0 | **0**, then drop bar, l=3 |
| 6 | the | not a word, reset | {} | 9 | |
| 9 | foo | add | foo | 9 | |
| 12 | bar | add, count = 2 | foo, bar | 9 | **9**, drop foo, l=12 |
| 15 | man | reset | {} | 18 | |

Offsets 1 and 2 find nothing. Result `[0, 9]`.

## Complexity

- **Time:** O(w · (n / w) · w) = O(n · w): each offset visits `n/w` chunks, each `substr`/hash costs O(w).
- **Space:** O(m · w) for the two hash maps.

## Edge Cases

- `|s| < m · w`: no answer.
- Duplicate words (`["foo","foo"]`): counts must match, not just presence.
- Overlapping answers (`[6, 9, 12]` above) are all reported.
- A non-word chunk must reset the whole window.

## Tips & Tricks

- "All words have the **same length**" is the hint: slide by `w`, and run `w` offsets.
- Compare **counts** (hash maps), never sets; duplicates are common in tests.
- The shrink loop when a word overflows its count is the same as in #57.
- Easier version to code first: brute force per start index with an early break on mismatch.

## Interview Follow-ups

- Words of **different** lengths: becomes a backtracking / Trie problem, no fixed window.
- Return the substrings, or just the count.
- Find all anagrams of `p` in `s` (the character version with `w = 1`).
- Minimum window containing all words (not necessarily contiguous chunks).
