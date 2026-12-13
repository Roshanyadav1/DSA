---
title: "Suffix Array / Trie problems"
number: 70
slug: 070-suffix-array-trie-problems
level: Advanced
difficulty: Hard
patterns: [suffix-array, lcp-array, trie]
link: https://leetcode.com/problems/longest-duplicate-substring/
---

## Problem

Build the **suffix array** (SA) of a string `s` (the starting indices of all suffixes in sorted order)
and its **LCP array** (`lcp[i]` = longest common prefix of suffixes `SA[i-1]` and `SA[i]`). Use them
to answer two classic queries:

1. The **longest repeated substring** (occurs at least twice, occurrences may overlap).
2. The number of **distinct substrings**.

- **Input:** a string `s` (`1 ≤ |s| ≤ 10⁵`, lowercase).
- **Output:** `SA`, `LCP`, the longest repeated substring, and the distinct-substring count.

## Example

```text
Input:  s = "banana"
Suffixes sorted: a(5), ana(3), anana(1), banana(0), na(4), nana(2)
SA  = [5, 3, 1, 0, 4, 2]
LCP = [0, 1, 3, 0, 0, 2]
Longest repeated substring = "ana"    (max LCP = 3)
Distinct substrings = 21 - (0+1+3+0+0+2) = 15
```

## Approach

**Intuition:** sorting puts suffixes that share long prefixes **next to each other**. So any repeated
substring is a common prefix of two **adjacent** suffixes in SA, and the LCP array captures all of them.

- Longest repeated substring = the max of `lcp[i]`.
- Each suffix `SA[i]` contributes `n - SA[i]` prefixes, but `lcp[i]` of them were already counted by the
  previous suffix, so distinct substrings = `n(n+1)/2 - Σ lcp[i]`.

Brute force: sort all suffixes as strings, O(n² log n). A Trie of all suffixes (#69) is O(n²) memory.

1. **Suffix array by prefix doubling:** `rank[i] = s[i]`. For `k = 1, 2, 4, ...`, sort indices by the
   pair `(rank[i], rank[i+k])` (use `-1` past the end), then re-rank; equal pairs get equal ranks. Stop
   when all ranks are distinct.
2. **Kasai LCP in O(n):** go through suffixes in **text order**; keep `h`. For suffix `i` with SA
   position `p > 0`, compare with `j = SA[p-1]` starting from `h`; store `lcp[p] = h`; then `h--`
   (dropping the first character loses at most 1 of common prefix).
3. Answer the queries from `lcp`.

## Dry Run

Prefix doubling on `s = "banana"` (ranks shown per index 0..5)

| k | key pairs (b a n a n a) | new ranks |
|---|---|---|
| start | chars | b=1, a=0, n=2: [1,0,2,0,2,0] |
| 1 | (1,0)(0,2)(2,0)(0,2)(2,0)(0,-1) | [2,1,3,1,3,0] |
| 2 | (2,3)(1,1)(3,3)(1,0)(3,-1)(0,-1) | [3,2,5,1,4,0], all distinct, stop |

Ordering indices by final rank gives SA = [5,3,1,0,4,2].

Kasai: `lcp` between `ana`/`anana` = 3 and `na`/`nana` = 2, so the max is 3, giving `"ana"`.

## Complexity

- **Time:** O(n log² n) for prefix doubling with `std::sort` (O(n log n) with radix sort); O(n) for Kasai.
- **Space:** O(n) for SA, rank, temp and LCP arrays.

## Edge Cases

- Single character: SA = [0], no repeated substring, 1 distinct substring.
- All same characters (`"aaaa"`): longest repeat is `n-1` characters (`"aaa"`), with overlapping occurrences.
- No repeats (`"abc"`): max LCP is 0, so the answer is `""`.
- Use `long long` for `n(n+1)/2` when `n` is large.

## Tips & Tricks

- "Longest repeated / common substring, distinct substrings, k-th substring" on big inputs means **SA + LCP**.
- The pair-sort with a sentinel `-1` beyond the end is the easiest correct SA to write in an interview.
- Kasai's `h--` trick is what makes LCP linear; remember to iterate in **text order**, not SA order.
- Small `n` or many-pattern queries: a **Trie** (or suffix trie) is simpler; for prefix search on a word
  list, always reach for a Trie first.
- Rolling hash + binary search is the alternative for longest duplicate substring (LeetCode 1044).

## Interview Follow-ups

- Longest common substring of two strings: SA of `a + '#' + b`, max LCP among adjacent suffixes from different strings.
- Count occurrences of a pattern: binary search the SA for the range of suffixes starting with it.
- k-th lexicographically smallest distinct substring (walk SA, skipping `lcp[i]` prefixes).
- Implement a Trie with insert/search/startsWith (LeetCode 208) and word search II (LeetCode 212).
