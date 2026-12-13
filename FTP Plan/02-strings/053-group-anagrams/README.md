---
title: "Group Anagrams"
number: 53
slug: 053-group-anagrams
level: Intermediate
related: dsa/03-hashing/problems/03-group-anagrams
difficulty: Medium
patterns: [hashing, canonical-key, sorting]
link: https://leetcode.com/problems/group-anagrams/
---

> 📖 Full deep-dive with more approaches: [Group Anagrams](../../../dsa/03-hashing/problems/03-group-anagrams/)

## Problem

Given an array of lowercase words `strs`, group together the words that are anagrams of each other.
Groups and the words inside them may be returned in any order.

- **Input:** `strs` (`1 ≤ n ≤ 10⁴`, each word length `0..100`).
- **Output:** a list of groups (lists of words).

## Example

```text
Input:  strs = ["eat", "tea", "tan", "ate", "nat", "bat"]
Output: [["eat","tea","ate"], ["tan","nat"], ["bat"]]
```

## Approach

**Intuition:** anagrams look different but share a **canonical form**. Sort the letters of each word
(`"eat"`, `"tea"`, `"ate"` all become `"aet"`) and use that as a hash-map key; every word goes into the
bucket of its key, so one pass groups everything.

Brute force: compare every pair of words with an anagram check, O(n²·k).

1. `unordered_map<string, vector<string>> groups`.
2. For each word `w`: `key = sorted(w)`; `groups[key].push_back(w)`.
3. Return the map's values.

O(n·k) variant: the key is the 26-letter count signature, e.g. `"1#0#0#...#"`.

## Dry Run

| word | key | groups after |
|---|---|---|
| eat | aet | aet:[eat] |
| tea | aet | aet:[eat,tea] |
| tan | ant | aet:[eat,tea], ant:[tan] |
| ate | aet | aet:[eat,tea,ate], ant:[tan] |
| nat | ant | ..., ant:[tan,nat] |
| bat | abt | ..., abt:[bat] |

## Complexity

- **Time:** O(n · k log k) with the sorted key (O(n · k) with the count key), where k is the max word length.
- **Space:** O(n · k) for the keys and grouped words.

## Edge Cases

- Empty string `""`: its key is `""`, forming its own group.
- Single word: one group.
- Duplicate words (`["a","a"]`) land in the same group.

## Tips & Tricks

- "Group things that are equivalent under reordering" means a **canonical key + hash map**.
- With the count key, add a separator (`#`) so counts like `1,11` and `11,1` don't collide.
- `groups[key]` auto-creates the vector; no need to check `count` first.
- `std::move` the vectors into the result to avoid copying.

## Interview Follow-ups

- Group shifted strings (`"abc"`, `"bcd"`): key is the sequence of letter differences.
- Return only the largest group, or the count of groups.
- Unicode words: sort code points, or count with a `map<char32_t,int>`.
- Find all anagrams of `p` inside `s` (sliding window, fixed size).
