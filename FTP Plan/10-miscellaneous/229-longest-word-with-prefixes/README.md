---
title: "Longest Word with Prefixes"
number: 229
slug: 229-longest-word-with-prefixes
level: Hashing & Trie
related: dsa/17-tries/problems/02-longest-word-in-dictionary
difficulty: Medium
patterns: [trie, dfs, strings]
link: https://leetcode.com/problems/longest-word-in-dictionary/
---

> 📖 Full deep-dive with more approaches: [Longest Word in Dictionary](../../../dsa/17-tries/problems/02-longest-word-in-dictionary/)

## Problem

Given a list of lowercase `words`, find the **longest word whose every prefix is also in the list**, so that it can be built one letter at a time (`a`, `ap`, `app`, …). Break ties by choosing the **lexicographically smallest** word. Return `""` if no word qualifies.

## Example

```text
Input:  words = ["a","banana","app","appl","ap","apply","apple"]
Output: "apple"
Explanation: "apple" and "apply" both have all prefixes present; "apple" < "apply".
             "banana" fails because "b" is not in the list.
```

```text
Input:  words = ["w","wo","wor","worl","world"]
Output: "world"
```

## Approach

**Intuition:** Put all words in a trie. A word is buildable exactly when **every node on its path has `isEnd = true`**. So DFS from the root, but only step into children that are word ends. The deepest node reached is the answer. Visiting children in `a → z` order and replacing the answer only on a *strictly* longer word gives the smallest word on ties for free.

Brute force: put the words in a hash set, and for each word check all its prefixes. That costs O(Σ L²). Sorting the words and growing a set of buildable words also works in O(Σ L log N).

1. Insert every word into a trie.
2. DFS from the root with a running `path`. Recurse into child `c` only if `child[c]->isEnd`.
3. At each node, if `path.size() > best.size()`, set `best = path`.
4. Return `best`.

## Dry Run

Words: `a, ap, app, appl, apple, apply, banana`. The DFS only follows `isEnd` nodes:

| Path | isEnd? | best after |
|------|--------|-----------|
| a | ✓ | a |
| ap | ✓ | ap |
| app | ✓ | app |
| appl | ✓ | appl |
| apple | ✓ | apple (len 5) |
| apply | ✓ | apple (not strictly longer) |
| b | ✗ | skip the whole banana branch |

## Complexity

- **Time:** O(total characters), because each trie node is inserted once and visited at most once.
- **Space:** O(total characters × 26) for the trie, plus O(L) recursion depth.

## Edge Cases

- No single-letter word, so nothing is buildable: return `""`.
- Several words of the same max length: the alphabetical DFS order picks the smallest.
- Duplicate words do not matter.
- A long word missing one middle prefix (`appl` absent) is cut off at that point.

## Tips & Tricks

- "Every prefix must exist" means walking a trie where each step must land on `isEnd`.
- Get the lexicographic tie-break for free with an ordered DFS plus a **strict** `>` comparison.
- Common mistake: checking only that the *path* exists. Prefixes must be actual **words**.
- The sorting alternative: sort the words, then keep a set of built words. A word is buildable if `word minus its last char` is in the set.

## Interview Follow-ups

- Return all words of the maximum length.
- Prefixes must be built by **appending or prepending** a character (needs a different structure).
- Longest word made of **other words concatenated** (LeetCode 472, *Concatenated Words*).
- Handle a streaming dictionary where words keep arriving.
