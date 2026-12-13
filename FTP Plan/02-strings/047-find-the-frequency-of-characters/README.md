---
title: "Find the frequency of characters"
number: 47
slug: 047-find-the-frequency-of-characters
level: Basic
difficulty: Easy
patterns: [frequency-count, hashing]
link: https://www.geeksforgeeks.org/print-the-frequency-of-each-character-in-alphabetical-order/
---

## Problem

Given a string `s`, report how many times each distinct character occurs. Print the characters in
alphabetical (ASCII) order, each with its count.

- **Input:** a string `s` (ASCII).
- **Output:** pairs `character: count` for every character that appears.

## Example

```text
Input:  s = "banana"
Output: a: 3, b: 1, n: 2

Input:  s = "hello world"
Output: ' ': 1, d: 1, e: 1, h: 1, l: 3, o: 2, r: 1, w: 1
```

## Approach

**Intuition:** the character itself can be the array index. A `char` is just a small integer
(0..255), so `freq[c]++` is a perfect, collision-free hash map. One pass fills it, and a second pass
over the 256 slots prints them already in ASCII order.

Brute force: for each character, count it by scanning the whole string (and skip ones already
printed), O(n²).

Optimal (counting array):

1. `int freq[256] = {0}`.
2. For each `c` in `s`: `freq[(unsigned char)c]++`.
3. For `c = 0..255`: if `freq[c] > 0`, output `(c, freq[c])`.

If you need **first-appearance order** instead, do a second pass over `s` and print each character
the first time you meet it (then zero its count).

## Dry Run

`s = "banana"`

| i | c | freq[a] | freq[b] | freq[n] |
|---|---|---|---|---|
| 0 | b | 0 | 1 | 0 |
| 1 | a | 1 | 1 | 0 |
| 2 | n | 1 | 1 | 1 |
| 3 | a | 2 | 1 | 1 |
| 4 | n | 2 | 1 | 2 |
| 5 | a | 3 | 1 | 2 |

Output scan: `a:3`, `b:1`, `n:2`.

## Complexity

- **Time:** O(n + 256) = O(n), one pass plus a fixed-size scan.
- **Space:** O(1), a 256-int table independent of `n`.

## Edge Cases

- Empty string: nothing printed.
- Spaces and punctuation are counted like any other character (filter if the problem asks).
- Case sensitivity: `'A'` and `'a'` are separate unless you `tolower` first.
- Non-ASCII bytes: cast to `unsigned char` before indexing.

## Tips & Tricks

- Any "count / frequency / how many times" question on characters means a **counting array** first.
- Use `int[26]` with `c - 'a'` for lowercase-only input, `int[256]` for general bytes.
- `map<char,int>` gives sorted order for free; `unordered_map` is fine when order doesn't matter.
- This table is the building block for anagram (#45), first unique (#46) and sliding-window problems.

## Interview Follow-ups

- Sort characters by frequency (LeetCode 451, bucket sort by count).
- Print in order of first appearance instead of alphabetical.
- Find the character with maximum frequency (break ties by smallest character).
- Top-k frequent characters or words (heap or bucket sort).
