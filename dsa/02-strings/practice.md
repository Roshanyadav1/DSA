---
title: Strings – Practice Set
type: practice
---

## Easy

| # | Problem | Pattern | Link | Hint |
|---|---|---|---|---|
| 1 | Reverse String | Two pointers | https://leetcode.com/problems/reverse-string/ | Swap ends, move inward. |
| 2 | Valid Palindrome | Two pointers | https://leetcode.com/problems/valid-palindrome/ | Skip non-alphanumerics. |
| 3 | Valid Anagram | Frequency array | https://leetcode.com/problems/valid-anagram/ | 26 counters. |
| 4 | Longest Common Prefix | Vertical scan | https://leetcode.com/problems/longest-common-prefix/ | Compare column by column. |
| 5 | First Unique Character in a String | Frequency array | https://leetcode.com/problems/first-unique-character-in-a-string/ | Two passes. |
| 6 | Ransom Note | Frequency array | https://leetcode.com/problems/ransom-note/ | Count magazine, consume note. |
| 7 | Isomorphic Strings | Two maps | https://leetcode.com/problems/isomorphic-strings/ | Map both directions. |

## Medium

| # | Problem | Pattern | Link | Hint |
|---|---|---|---|---|
| 1 | Reverse Words in a String | Tokenise / reverse | https://leetcode.com/problems/reverse-words-in-a-string/ | Reverse all, then each word. |
| 2 | String Compression | Read/write pointers | https://leetcode.com/problems/string-compression/ | Write count digits one by one. |
| 3 | Longest Palindromic Substring | Expand around center | https://leetcode.com/problems/longest-palindromic-substring/ | 2n−1 centers. |
| 4 | Group Anagrams | Hashing | https://leetcode.com/problems/group-anagrams/ | Sorted string as key. |
| 5 | String to Integer (atoi) | Parsing | https://leetcode.com/problems/string-to-integer-atoi/ | Whitespace, sign, overflow. |
| 6 | Longest Repeating Character Replacement | Sliding window | https://leetcode.com/problems/longest-repeating-character-replacement/ | window − maxFreq ≤ k. |
| 7 | Decode String | Stack | https://leetcode.com/problems/decode-string/ | Push (string, count) on '['. |

## Hard

| # | Problem | Pattern | Link | Hint |
|---|---|---|---|---|
| 1 | Minimum Window Substring | Sliding window + counts | https://leetcode.com/problems/minimum-window-substring/ | Track "formed" count. |
| 2 | Find the Index of the First Occurrence (KMP) | KMP / LPS | https://leetcode.com/problems/find-the-index-of-the-first-occurrence-in-a-string/ | Build the LPS array. |
| 3 | Shortest Palindrome | KMP | https://leetcode.com/problems/shortest-palindrome/ | LPS of `s + '#' + rev(s)`. |
| 4 | Text Justification | Simulation | https://leetcode.com/problems/text-justification/ | Greedy line packing. |
| 5 | Valid Number | Parsing / state machine | https://leetcode.com/problems/valid-number/ | Track seenDigit, seenDot, seenExp. |

## Revision Plan

- **Day 1:** All Easy problems. Write the 26-counter and two-pointer palindrome templates from memory.
- **Day 3:** Redo Reverse Words and String Compression without notes; dry-run with multiple spaces / long runs (≥ 10).
- **Day 7:** Longest Palindromic Substring, Group Anagrams, atoi. Explain each approach in two sentences.
- **Day 21:** Timed (60 min): Minimum Window Substring + one Medium. Review KMP's LPS construction.
