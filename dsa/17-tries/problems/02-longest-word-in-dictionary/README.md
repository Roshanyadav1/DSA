---
title: Longest Word in Dictionary
slug: longest-word-in-dictionary
difficulty: Medium
order: 2
patterns: [trie, dfs, strings]
companies: [Google, Pinterest, Amazon]
leetcode: https://leetcode.com/problems/longest-word-in-dictionary/
---

## Problem

Given a list of words, return the **longest word that can be built one character at a time** by
other words in the list — i.e. every prefix of it (length 1, 2, …) is also in the list. If
several answers have the same length, return the **lexicographically smallest**. If none, return
`""`.

## Examples

```text
Input:  words = ["w", "wo", "wor", "worl", "world"]
Output: "world"
Explanation: w → wo → wor → worl → world, each step is a word in the list.
```

```text
Input:  words = ["a", "banana", "app", "appl", "ap", "apply", "apple"]
Output: "apple"
Explanation: Both "apple" and "apply" can be built (a, ap, app, appl, …);
             "apple" < "apply" lexicographically. "banana" fails ("b" is missing).
```

```text
Input:  words = ["yo", "ew", "fc", "zrc", "yodn", "fcm", "qm", "qmo", "fcmz", "z", "ypq"]
Output: "z"
Explanation: Every longer word misses a 1-letter prefix ("y", "e", "f", "q" aren't words), except "z".
```

## Constraints

- `1 <= words.length <= 1000`
- `1 <= words[i].length <= 30`
- Lowercase English letters only.

## Intuition

"Every prefix must also be a word" is a **prefix** condition → trie.

Insert all words. A word is buildable exactly when **every node on its path is an end-of-word
node**. So run a DFS from the root that only steps into children with `isEnd = true`. The
deepest node reached is the answer.

Tie-break for free: visit children in order `a..z` and only replace the best answer when the new
word is **strictly longer** — the first word found at a given length is the lexicographically
smallest.

## Approach 1: Brute Force

**Sort + hash set** (a solid alternative, simpler than it looks):

1. Sort `words` lexicographically (so shorter prefixes come before their extensions and ties are
   alphabetical).
2. `built = {""}`. For each word `w`: if `w` minus its last char is in `built`, add `w` to
   `built` and update the answer if `w` is longer.

Time `O(Σ L · log N)` for sorting (string comparisons) + `O(Σ L)` hashing. Totally acceptable here.

A truly brute approach checks every prefix of every word against the list: `O(N · L² )` with a
hash set, or `O(N² · L²)` with linear search.

## Approach 2: Optimal

1. Build a trie of all words; at each end node store the word index (or the word itself).
2. DFS(node, depth):
   - For `c` in `'a'..'z'`: if `child[c]` exists **and** `child[c]->isEnd`:
     - The word at that child has length `depth + 1`; if longer than the best, record it.
     - Recurse into the child.
3. Return the best word (`""` if the root has no end-of-word children).

## Dry Run

Example 2: words `a, banana, app, appl, ap, apply, apple`.

Trie (`*` = isEnd):

```
root
├── a*
│   └── p*            "ap"
│       └── p*        "app"
│           └── l*    "appl"
│               ├── e*  "apple"
│               └── y*  "apply"
└── b                 (not an end — "b" is not a word)
    └── a → n → a → n → a*   "banana"
```

DFS (children visited a → z, only through `*` nodes):

| step | visit | isEnd? | length | best before | best after |
|---|---|---|---|---|---|
| 1 | "a" | yes | 1 | "" | "a" |
| 2 | "ap" | yes | 2 | "a" | "ap" |
| 3 | "app" | yes | 3 | "ap" | "app" |
| 4 | "appl" | yes | 4 | "app" | "appl" |
| 5 | "apple" | yes | 5 | "appl" | "apple" |
| 6 | "apply" | yes | 5 | "apple" | "apple" (not strictly longer) |
| 7 | "b" | **no** → don't enter | – | "apple" | "apple" |

Answer **"apple"**.

## Complexity

- **Time:** `O(Σ L)` to build the trie + `O(Σ L)` for the DFS (each node visited at most once,
  26 child checks each) → `O(26 · Σ L)`.
- **Space:** `O(26 · Σ L)` trie nodes + `O(max L)` recursion depth (≤ 30).

## Edge Cases

- No single-letter words → nothing buildable → `""`.
- Multiple answers of the same length → lexicographically smallest by visiting `a..z` and using `>`.
- Duplicate words → harmless (same path).
- A long word whose prefixes exist except one in the middle (e.g. missing "wor") → DFS stops there.

## Follow-ups & Interview Tips

- **BFS variant:** level-order through end nodes; the last node of the last level (with children
  pushed in reverse order) gives the answer.
- **Longest Word With All Prefixes** (LC 1858) — identical problem.
- **Words can be built by appending OR prepending?** Need a second trie (reversed) or a set-based BFS.
- Mention both trie and sort+set solutions and their trade-offs — interviewers like that you
  know the simpler alternative.

## Related Problems

- [Longest Word With All Prefixes](https://leetcode.com/problems/longest-word-with-all-prefixes/)
- [Implement Trie (Prefix Tree)](../01-implement-trie/)
- [Longest Word in Dictionary through Deleting](https://leetcode.com/problems/longest-word-in-dictionary-through-deleting/)
- [Concatenated Words](https://leetcode.com/problems/concatenated-words/)
