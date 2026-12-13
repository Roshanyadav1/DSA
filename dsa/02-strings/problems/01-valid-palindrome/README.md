---
title: Valid Palindrome
slug: valid-palindrome
difficulty: Easy
order: 1
patterns: [string, two-pointers]
companies: [Meta, Microsoft, Amazon, Apple]
leetcode: https://leetcode.com/problems/valid-palindrome/
visualizer: valid-palindrome
---

## Problem

A phrase is a palindrome if, after converting all uppercase letters to lowercase and removing
every non-alphanumeric character, it reads the same forward and backward. Given a string `s`,
return `true` if it is a palindrome.

## Examples

```text
Input:  s = "A man, a plan, a canal: Panama"
Output: true
Explanation: cleaned string is "amanaplanacanalpanama", which is a palindrome.
```

```text
Input:  s = "race a car"
Output: false
Explanation: "raceacar" reversed is "racaecar".
```

```text
Input:  s = " "
Output: true
Explanation: after cleaning it is the empty string, which is a palindrome.
```

## Constraints

- `1 ≤ s.length ≤ 2 · 10⁵`
- `s` consists of printable ASCII characters.

## Intuition

A palindrome mirrors around its center, so compare the **first** valid character with the **last**,
the second with the second-to-last, and so on → **two pointers moving inward**. Instead of building
a cleaned copy, let each pointer *skip* characters that don't count.

```
 "A man, a plan, a canal: Panama"
  ^                            ^
  l                            r      'a' vs 'a' ✓  -> move both inward
     ^                       ^
     l                       r        'm' vs 'm' ✓  (l skipped ' ')
 ...pointers meet in the middle -> true
```

## Approach 1: Brute Force

Build `clean` by keeping `tolower(c)` for every alphanumeric `c`, then compare `clean` with its
reverse. O(n) time but **O(n) extra space** for the two strings.

## Approach 2: Optimal

1. `l = 0`, `r = n − 1`.
2. While `l < r`:
   1. While `l < r` and `s[l]` is not alphanumeric → `l++`.
   2. While `l < r` and `s[r]` is not alphanumeric → `r--`.
   3. If `tolower(s[l]) != tolower(s[r])` → return false.
   4. `l++`, `r--`.
3. Return true.

## Dry Run

`s = "race a car"` (indices 0..9: r a c e ␣ a ␣ c a r)

| Step | l | s[l] | r | s[r] | compare | result |
|---|---|---|---|---|---|---|
| 1 | 0 | r | 9 | r | equal | continue |
| 2 | 1 | a | 8 | a | equal | continue |
| 3 | 2 | c | 7 | c | equal | continue |
| 4 | 3 | e | 6→5 (skip ␣) | a | e ≠ a | **false** |

## Complexity

- **Time:** O(n) — each pointer moves at most `n` steps in total (skips included).
- **Space:** O(1).

## Edge Cases

- String with no alphanumerics (`" "`, `".,"`) → true.
- Mixed case (`"Aa"`) → true after `tolower`.
- Digits count: `"0P"` → `'0'` vs `'p'` → false.
- Non-ASCII bytes → cast to `unsigned char` before calling `isalnum`/`tolower`.

## Follow-ups & Interview Tips

- **Valid Palindrome II** (delete at most one char): on the first mismatch, try skipping `l` *or*
  `r` and check the rest with a plain two-pointer check — O(n).
- Mention the inner `l < r` guards; forgetting them causes out-of-range access on strings like `".,"`.
- Explain why the O(1) version is preferable: no extra allocations for long strings.

## Related Problems

- [Valid Palindrome II](https://leetcode.com/problems/valid-palindrome-ii/)
- [Palindrome Number](https://leetcode.com/problems/palindrome-number/)
- [Longest Palindromic Substring](https://leetcode.com/problems/longest-palindromic-substring/)
- [Palindrome Linked List](https://leetcode.com/problems/palindrome-linked-list/)
