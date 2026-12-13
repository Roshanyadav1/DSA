---
title: Strings
slug: strings
order: 2
summary: Character counting, two pointers, sliding windows, pattern matching and string DP, from reversing a string to suffix arrays.
---

## Overview

This section trains you to treat a string as an array of characters with a small alphabet, and to
pick the right tool from the problem's wording. Questions #41–#70 of the FTP plan are covered here.
**Question #63 is missing from the source PDF**, so the numbering jumps from #62 to #64.

Key patterns:

- **Frequency counting:** `int cnt[26]` / `int cnt[256]` as a perfect hash map (anagrams, first unique, frequencies).
- **Two pointers:** reverse, palindrome checks, in-place compaction with a read/write pointer.
- **Sliding window:** longest/shortest substring under a constraint (no repeats, at most `k` changes, covers `t`).
- **Hashing with canonical keys:** sorted word or count signature as a map key (group anagrams).
- **Stack:** bracket matching and "most recent first" problems.
- **Pattern matching:** rolling hash (Rabin-Karp), KMP prefix function, Z-algorithm, `s + s` rotation trick.
- **String DP:** LCS family (LCS, SCS), regex/wildcard matching, word break, palindrome tables.
- **Suffix structures:** Trie of suffixes, suffix array + LCP for repeated/distinct substrings.

## Problems

| # | Problem | Level | Difficulty | Pattern | Animated |
|---|---|---|---|---|---|
| 41 | [Reverse a string](./041-reverse-a-string/) | Basic | Easy | two-pointers | |
| 42 | [Check a palindrome string](./042-check-a-palindrome-string/) | Basic | Easy | two-pointers | ▶ |
| 43 | [Count vowels and consonants](./043-count-vowels-and-consonants/) | Basic | Easy | string-traversal | |
| 44 | [Remove duplicates from a string](./044-remove-duplicates-from-a-string/) | Basic | Easy | hashing | |
| 45 | [Check an anagram of two strings](./045-check-an-anagram-of-two-strings/) | Basic | Easy | frequency-count | |
| 46 | [Find first non-repeating character](./046-find-first-non-repeating-character/) | Basic | Easy | frequency-count | |
| 47 | [Find the frequency of characters](./047-find-the-frequency-of-characters/) | Basic | Easy | frequency-count | |
| 48 | [Convert string to integer (atoi)](./048-convert-string-to-integer/) | Basic | Medium | parsing | |
| 49 | [Longest common prefix](./049-longest-common-prefix/) | Basic | Easy | vertical-scan | |
| 50 | [Check the rotation of another string](./050-check-the-rotation-of-another-string/) | Basic | Easy | string-concatenation | |
| 51 | [Longest Palindromic Substring](./051-longest-palindromic-substring/) | Intermediate | Medium | expand-around-center | |
| 52 | [Longest Repeating Character Replacement](./052-longest-repeating-character-replacement/) | Intermediate | Medium | sliding-window | |
| 53 | [Group Anagrams](./053-group-anagrams/) | Intermediate | Medium | hashing | |
| 54 | [Valid Parentheses](./054-valid-parentheses/) | Intermediate | Easy | stack | ▶ |
| 55 | [Minimum window substring](./055-minimum-window-substring/) | Intermediate | Hard | sliding-window | |
| 56 | [Substring with concatenation of all words](./056-substring-with-concatenation-of-all-words/) | Intermediate | Hard | sliding-window | |
| 57 | [Longest substring without repeating characters](./057-longest-substring-without-repeating-characters/) | Intermediate | Medium | sliding-window | ▶ |
| 58 | [Count and Say problem](./058-count-and-say-problem/) | Intermediate | Medium | simulation | |
| 59 | [Rabin-Karp string matching](./059-rabin-karp-string-matching/) | Intermediate | Medium | rolling-hash | |
| 60 | [Z-Algorithm / KMP Pattern Searching](./060-z-algorithm-kmp-pattern-searching/) | Intermediate | Medium | kmp | ▶ |
| 61 | [Smallest window that contains all characters of another string](./061-smallest-window-that-contains-all-characters-of/) | Advanced | Hard | sliding-window | |
| 62 | [Word Break problem](./062-word-break-problem/) | Advanced | Medium | dynamic-programming | |
| 64 | [Regular Expression Matching](./064-regular-expression-matching/) | Advanced | Hard | dynamic-programming | |
| 65 | [Wildcard Matching](./065-wildcard-matching/) | Advanced | Hard | dynamic-programming | |
| 66 | [Longest Common Subsequence](./066-longest-common-subsequence/) | Advanced | Medium | dynamic-programming | ▶ |
| 67 | [Shortest Common Supersequence](./067-shortest-common-supersequence/) | Advanced | Hard | dynamic-programming | |
| 68 | [Palindrome Partitioning](./068-palindrome-partitioning/) | Advanced | Medium | backtracking | |
| 69 | [Count distinct substrings](./069-count-distinct-substrings/) | Advanced | Hard | trie | |
| 70 | [Suffix Array / Trie problems](./070-suffix-array-trie-problems/) | Advanced | Hard | suffix-array | |

*#63 does not appear in the source PDF, so there is no folder for it.*

## Study Order & Tips

Suggested order (grouped by pattern rather than strictly by number):

1. **Warm-up traversal and two pointers:** #41, #42, #43, #44, #50.
2. **Counting tables:** #47, #45, #46, then #53.
3. **Parsing and simulation:** #48, #49, #58, #54.
4. **Sliding window:** #57, then #52, #55, #61, finally #56.
5. **Palindromes:** #51, then #68.
6. **Pattern matching:** #59, #60.
7. **String DP:** #62, #66, #67, then #65 and #64.
8. **Suffix structures:** #69, #70.

Tips:

- Read the alphabet constraint first: lowercase only means `int[26]`; general ASCII means `int[256]` with `unsigned char` indices.
- "Substring" means contiguous (window / expand / KMP); "subsequence" means order only (LCS-style DP). Mixing them up is the most common mistake.
- For every sliding-window problem, write down the **validity condition** first (`no repeats`, `len - maxFreq <= k`, `missing == 0`), then the expand/shrink loop.
- Use `int` indices and `(int)s.size()`; `s.size() - 1` on an empty string underflows.
- Avoid `s = s + c` in loops (O(n²)); use `s += c` or `push_back`, and build backwards then `reverse` once.
- For string DP, size tables `(n+1) × (m+1)` so row/column 0 represent empty prefixes, and compare `s[i-1]`.
- When two strings are compared many times, think hashing (Rabin-Karp) or preprocessing (KMP, suffix array).
- Several problems link to deeper write-ups in `dsa/`; read those after solving the compact version here.
