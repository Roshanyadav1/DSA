---
title: "Implement Trie (Prefix Tree)"
number: 227
slug: 227-implement-trie
level: Hashing & Trie
visualizer: trie-insert
related: dsa/17-tries/problems/01-implement-trie
difficulty: Medium
patterns: [trie, design, strings]
link: https://leetcode.com/problems/implement-trie-prefix-tree/
---

> 📖 Full deep-dive with more approaches: [Implement Trie (Prefix Tree)](../../../dsa/17-tries/problems/01-implement-trie/)

## Problem

Design a `Trie` over lowercase letters with:

- `insert(word)`: add `word`.
- `search(word)`: return `true` if `word` was inserted (exact match).
- `startsWith(prefix)`: return `true` if any inserted word begins with `prefix`.

## Example

```text
Input:
  ["Trie","insert","search","search","startsWith","insert","search"]
  [[],    ["apple"],["apple"],["app"], ["app"],     ["app"], ["app"]]
Output:
  [null,  null,    true,    false,   true,        null,    true]
```

## Approach

**Intuition:** Words that share a prefix share a path from the root. Each node is one character position and has up to 26 children. A flag `isEnd` marks "a word stops here". This flag is the only thing that separates `search` (a full word) from `startsWith` (any path).

Brute force: keep a list of words and scan all of them per query. That costs O(N·L) per query.

1. Each node has `child[26]` (all null at first) and `isEnd = false`.
2. `insert`: walk from the root, creating any missing child for each character, then set `isEnd = true` on the last node.
3. `walk(s)`: follow the children for each character. Return null as soon as an edge is missing.
4. `search(w)` = `walk(w) != null && walk(w)->isEnd`. `startsWith(p)` = `walk(p) != null`.

## Dry Run

| Op | Path walked | New nodes | Result |
|----|-------------|-----------|--------|
| insert("apple") | a→p→p→l→e | 5 | e.isEnd = true |
| search("apple") | a→p→p→l→e | 0 | isEnd → true |
| search("app") | a→p→p | 0 | isEnd false → false |
| startsWith("app") | a→p→p | 0 | path exists → true |
| insert("app") | a→p→p | 0 | second p.isEnd = true |
| search("app") | a→p→p | 0 | true |

## Complexity

- **Time:** O(L) per operation, where L is the word or prefix length, because there is one step per character.
- **Space:** O(total characters × 26) in the worst case, since each node stores 26 pointers.

## Edge Cases

- A word that is a prefix of another (`app` vs `apple`). This is why the `isEnd` flag exists.
- Inserting the same word twice is harmless.
- An empty prefix: `startsWith("")` is `true` (the root exists).
- Searching a word longer than any path returns `false` at the first missing edge.

## Tips & Tricks

- Look for prefix queries, autocomplete, or "many words, one dictionary". These point to a trie.
- Write one `walk()` helper and build `search` and `startsWith` on it. That avoids duplicated loops.
- Common mistake: `search` returning `true` just because the path exists. You must also check `isEnd`.
- For non-lowercase alphabets, use `unordered_map<char, Node*>` children instead of a fixed array.

## Interview Follow-ups

- Add `delete(word)`, pruning nodes that no longer lead to any word.
- Count the words that share a prefix (store a `prefixCount` in each node).
- Search with a `.` wildcard (LeetCode 211, *Add and Search Word*).
- Word Search II: run a trie together with grid DFS.
