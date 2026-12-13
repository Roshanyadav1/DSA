---
title: Permutation in String
slug: permutation-in-string
difficulty: Medium
order: 4
patterns: [sliding-window, fixed-window, hashing, string]
companies: [Microsoft, Amazon, Meta, Oracle]
leetcode: https://leetcode.com/problems/permutation-in-string/
---

## Problem

Given two strings `s1` and `s2`, return `true` if `s2` contains a **permutation** of `s1` as a
contiguous substring — i.e., some substring of `s2` is an anagram of `s1`.

## Examples

```text
Input:  s1 = "ab", s2 = "eidbaooo"
Output: true
Explanation: s2 contains "ba", which is a permutation of "ab".
```

```text
Input:  s1 = "ab", s2 = "eidboaoo"
Output: false
Explanation: no length-2 substring of s2 has exactly one 'a' and one 'b'.
```

```text
Input:  s1 = "adc", s2 = "dcda"
Output: true
Explanation: "cda" is a permutation of "adc".
```

## Constraints

- `1 <= s1.length, s2.length <= 10^4`
- Both strings contain only lowercase English letters.

## Intuition

Two strings are permutations of each other **iff they have the same character counts**.
Any matching substring of `s2` must have length exactly `|s1|`, so this is a **fixed window of size
`|s1|`** sliding over `s2`, where the window state is a 26-entry count array.

```text
s1 = "ab"  → need: a=1 b=1
s2 = e i d b a o o o
           [b a]      → have: a=1 b=1  ✓ match
```

## Approach 1: Brute Force

For every substring of `s2` with length `m = |s1|`, sort it and compare with sorted `s1`.

- Time: **O((n−m+1) · m log m)**.
- Space: **O(m)**.

## Approach 2: Optimal

Fixed window + count arrays (optionally with a `matches` counter for O(1) comparisons):

1. If `m > n`, return false.
2. Build `need[26]` from `s1`.
3. Slide over `s2` with index `r`:
   1. `have[s2[r]]++` (enters).
   2. If `r >= m`, `have[s2[r−m]]--` (leaves) to keep the window length `m`.
   3. If `have == need`, return true (comparing two 26-arrays is O(26) = O(1)).
4. Return false.

**Optimization:** keep `matches` = number of letters (out of 26) whose counts agree; update it
only for the two letters that changed. Then the check is `matches == 26`.

## Dry Run

`s1 = "ab"`, `s2 = "eidbaooo"`, `m = 2`, need = {a:1, b:1}

| r | enters | leaves | window | have (non-zero) | equal? |
|---|---|---|---|---|---|
| 0 | e | – | e | e:1 | no |
| 1 | i | – | ei | e:1 i:1 | no |
| 2 | d | e | id | i:1 d:1 | no |
| 3 | b | i | db | d:1 b:1 | no |
| 4 | a | d | ba | b:1 a:1 | **yes → true** |

## Complexity

- **Time: O(n · 26) = O(n)** where n = |s2| (O(n) exactly with the `matches` trick).
- **Space: O(26) = O(1)**.

## Edge Cases

- `|s1| > |s2|` → false immediately.
- `s1 == s2` → true.
- Repeated letters in `s1` (e.g., `"aab"`) — counts handle multiplicity naturally.
- Match at the very end of `s2` — make sure the final window is checked.

## Follow-ups & Interview Tips

- *Return all start indices?* That's [Find All Anagrams in a String](https://leetcode.com/problems/find-all-anagrams-in-a-string/) — push `r − m + 1` instead of returning.
- *Unicode / large alphabet?* Use `unordered_map<char,int>` and a "matched keys" counter.
- Mention that `vector<int> == vector<int>` compares element-wise in O(26).

## Related Problems

- [Find All Anagrams in a String](https://leetcode.com/problems/find-all-anagrams-in-a-string/)
- [Valid Anagram](https://leetcode.com/problems/valid-anagram/)
- [Minimum Window Substring](https://leetcode.com/problems/minimum-window-substring/)
- [Maximum Sum Subarray of Size K](../01-max-sum-subarray-size-k/)
