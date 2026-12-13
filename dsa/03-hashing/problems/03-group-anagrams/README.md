---
title: Group Anagrams
slug: group-anagrams
difficulty: Medium
order: 3
patterns: [hashing, string, sorting]
companies: [Amazon, Meta, Uber, Bloomberg, Microsoft]
leetcode: https://leetcode.com/problems/group-anagrams/
---

## Problem

Given an array of strings `strs`, group the anagrams together (words made of exactly the same
letters with the same counts). Return the groups in any order.

## Examples

```text
Input:  strs = ["eat", "tea", "tan", "ate", "nat", "bat"]
Output: [["eat","tea","ate"], ["tan","nat"], ["bat"]]
```

```text
Input:  strs = [""]
Output: [[""]]
```

```text
Input:  strs = ["a"]
Output: [["a"]]
```

## Constraints

- `1 ≤ strs.length ≤ 10⁴`
- `0 ≤ strs[i].length ≤ 100`
- `strs[i]` consists of lowercase English letters.

## Intuition

Anagrams look different but share an **invariant**. If we can compute a *canonical key* that is
identical for all anagrams and different otherwise, a hash map `key → list of words` does the
grouping in one pass.

Two good keys:

1. **Sorted string:** `"eat"`, `"tea"`, `"ate"` → `"aet"`.
2. **Letter-count signature:** `"eat"` → counts `a1 e1 t1` → e.g. `"1#0#0#0#1#...#1#..."`.

```
 word   ->  key      map
 eat        aet   {aet: [eat]}
 tea        aet   {aet: [eat, tea]}
 tan        ant   {aet: [eat, tea], ant: [tan]}
 ate        aet   {aet: [eat, tea, ate], ant: [tan]}
 nat        ant   {..., ant: [tan, nat]}
 bat        abt   {..., abt: [bat]}
```

## Approach 1: Brute Force

For each word, compare it with the representative of every existing group using an anagram check
(O(k) with counts). With `g` groups that's O(n · g · k) → O(n² · k) in the worst case (all
distinct), ~10¹⁰ — too slow.

## Approach 2: Optimal

1. `unordered_map<string, vector<string>> groups`.
2. For each word `s`:
   1. `key = s`, `sort(key)` (or build the 26-count signature).
   2. `groups[key].push_back(s)`.
3. Move every map value into the result vector.

## Dry Run

`strs = ["eat", "tea", "tan", "ate", "nat", "bat"]`

| Step | word | sorted key | groups after |
|---|---|---|---|
| 1 | eat | aet | aet:[eat] |
| 2 | tea | aet | aet:[eat,tea] |
| 3 | tan | ant | aet:[eat,tea], ant:[tan] |
| 4 | ate | aet | aet:[eat,tea,ate], ant:[tan] |
| 5 | nat | ant | aet:[…], ant:[tan,nat] |
| 6 | bat | abt | aet:[…], ant:[…], abt:[bat] |

Result: **3 groups**.

## Complexity

Let `n` = number of words, `k` = max word length.

- **Time:** O(n · k log k) with the sorted key; O(n · k) with the count signature (plus O(26)
  per key).
- **Space:** O(n · k) — keys and grouped strings.

## Edge Cases

- Empty string `""` → its key is `""`; still forms a valid group.
- All words identical or all distinct.
- Single word.

## Follow-ups & Interview Tips

- Discuss both keys; the count signature wins when words are long (`k log k` vs `k`).
- **Unicode / larger alphabets** → the sorted key still works; counts need a map.
- A **prime-product** key (assign each letter a prime, multiply) is clever but overflows — mention
  and reject it.
- Use `std::move` when transferring vectors from the map into the result to avoid copies.

## Related Problems

- [Valid Anagram](../../../02-strings/problems/02-valid-anagram/)
- [Group Shifted Strings](https://leetcode.com/problems/group-shifted-strings/)
- [Find All Anagrams in a String](https://leetcode.com/problems/find-all-anagrams-in-a-string/)
- [Print Anagrams Together (GFG)](https://www.geeksforgeeks.org/problems/print-anagrams-together/1)
