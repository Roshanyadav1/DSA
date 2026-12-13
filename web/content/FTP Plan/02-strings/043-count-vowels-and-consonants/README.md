---
title: "Count vowels and consonants"
number: 43
slug: 043-count-vowels-and-consonants
level: Basic
difficulty: Easy
patterns: [string-traversal, counting]
link: https://www.geeksforgeeks.org/program-count-vowels-consonant-string/
---

## Problem

Given a string `s`, count how many of its characters are **vowels** (`a e i o u`, either case) and how
many are **consonants** (any other English letter). Digits, spaces and punctuation are neither.

- **Input:** a string `s`.
- **Output:** two integers `vowels` and `consonants`.

## Example

```text
Input:  s = "Hello, World!"
Output: vowels = 3, consonants = 7
        (e, o, o)  and  (H, l, l, W, r, l, d)

Input:  s = "C++ 17"
Output: vowels = 0, consonants = 1
```

## Approach

**Intuition:** every character falls into exactly one bucket: vowel, consonant, or "not a letter". So
one pass with a classification per character is enough. The trap is that "not a vowel" is **not** the
same as "consonant": you must check that it's a letter first.

1. Initialise `vowels = consonants = 0`.
2. For each character `c`:
   1. If `!isalpha(c)`, skip it.
   2. Lowercase it: `c = tolower(c)`.
   3. If `c` is in `"aeiou"`, increment `vowels`, else increment `consonants`.
3. Return both counts.

## Dry Run

`s = "Hi, Ai"`

| i | c | letter? | lower | bucket | vowels | consonants |
|---|---|---|---|---|---|---|
| 0 | H | yes | h | consonant | 0 | 1 |
| 1 | i | yes | i | vowel | 1 | 1 |
| 2 | , | no | - | skip | 1 | 1 |
| 3 | ␣ | no | - | skip | 1 | 1 |
| 4 | A | yes | a | vowel | 2 | 1 |
| 5 | i | yes | i | vowel | 3 | 1 |

## Complexity

- **Time:** O(n), with one O(1) check per character.
- **Space:** O(1), just two counters.

## Edge Cases

- Empty string gives `0, 0`.
- Uppercase vowels (`'A'`, `'E'`): lowercase before checking.
- Digits, spaces, symbols: neither bucket.
- `'y'` is treated as a consonant unless the problem says otherwise.

## Tips & Tricks

- Write a tiny `isVowel(char)` helper; it shows up in many string problems (reverse vowels, etc.).
- Classic bug: `else consonants++` without the `isalpha` guard counts spaces and digits as consonants.
- Use `unsigned char` with `isalpha`/`tolower` to stay safe on non-ASCII bytes.
- A 26-entry lookup or a `string("aeiou").find(c)` both work; a `switch` is fastest to write.

## Interview Follow-ups

- Count vowels in every substring (each vowel at `i` contributes `(i+1)*(n-i)`).
- Reverse only the vowels of a string (two pointers that stop on vowels).
- Find the maximum number of vowels in any window of size `k` (sliding window).
