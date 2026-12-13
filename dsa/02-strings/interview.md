---
title: Strings – Interview Questions
type: interview
---

## Conceptual Questions

### Q1. Are strings mutable in C++? How is that different from Java/Python?

`std::string` is mutable — you can assign `s[i] = 'x'` and reverse in place. In Java and Python
strings are immutable, so every "modification" creates a new string; in-place O(1)-space answers
are only possible in C++ (or with char arrays).

### Q2. Why is `s = s + c` inside a loop slow?

`s + c` builds a brand-new string (copying all of `s`) and then assigns it — O(n) per iteration,
O(n²) overall. `s += c` appends in place with amortised O(1).

### Q3. How do you check whether two strings are anagrams?

Same length and identical character counts. Use a 26-int array: increment for `s`, decrement for
`t`, check all zeros. O(n) time, O(1) space (the alphabet is fixed). Sorting both is O(n log n).

### Q4. What's the complexity of `substr` and why does it matter?

O(len) — it copies characters. Calling `substr` inside a loop (e.g. for every prefix) silently
turns an O(n) algorithm into O(n²). Prefer indices or `string_view` (C++17) for read-only slices.

### Q5. Substring vs subsequence?

A substring is contiguous (O(n²) of them); a subsequence keeps order but may skip characters
(2ⁿ of them). "Longest palindromic substring" → expand around centers; "longest palindromic
subsequence" → DP.

### Q6. How would you check if a string is a palindrome ignoring case and punctuation?

Two pointers from both ends; advance each pointer past non-alphanumeric characters with
`isalnum`, compare `tolower` of both characters, move inward. O(n) time, O(1) space.

### Q7. How do you split a string into words in C++?

`stringstream ss(s); while (ss >> w) …` — `>>` skips any whitespace, so multiple/leading/trailing
spaces are handled automatically. For custom delimiters use `getline(ss, token, ',')`.

### Q8. How does string comparison work (`s < t`)?

Lexicographically: compare character by character; the first differing character decides; if one
is a prefix of the other, the shorter one is smaller. O(min(n, m)).

### Q9. What is string hashing / Rabin–Karp?

Map a string to a number: `h = Σ s[i] · pⁱ mod M`. A rolling hash lets you update the hash of a
sliding window in O(1), enabling O(n + m) average pattern matching. Collisions are possible, so
verify matches (or use double hashing).

### Q10. When would you use KMP?

For pattern search in guaranteed O(n + m). It precomputes the LPS (longest proper prefix that is
also a suffix) array for the pattern so the text pointer never moves backwards.

## Coding Questions Asked Frequently

| Problem | Companies | Key idea |
|---|---|---|
| Valid Palindrome | Meta, Microsoft, Amazon | Two pointers, skip non-alnum |
| Valid Anagram | Amazon, Bloomberg, Uber | 26-counter frequency |
| Longest Common Prefix | Google, Amazon, Adobe | Vertical scan |
| Reverse Words in a String | Microsoft, Amazon, Apple | Reverse whole + each word |
| Longest Palindromic Substring | Amazon, Microsoft, Google | Expand around 2n−1 centers |
| Longest Substring Without Repeating Characters | Amazon, Meta, Bloomberg | Sliding window + last index |
| String to Integer (atoi) | Meta, Microsoft, Amazon | Careful parsing + overflow |
| Minimum Window Substring | Meta, Google, Airbnb | Sliding window + need/have counts |

## How to Talk Through It

- **Clarify the character set:** lowercase only? ASCII? Unicode? Case-sensitive? Spaces/punctuation? This decides between `int[26]`, `int[256]`, or a hash map.
- **Clarify mutability and output:** may I modify the input? should I return a new string?
- Call out **hidden O(n) operations** (`substr`, `+`, `find`) when analysing complexity.
- Mention **empty string** and **single character** cases up front.
- For parsing problems, list the cases first (whitespace, sign, digits, overflow) then code them in order.
