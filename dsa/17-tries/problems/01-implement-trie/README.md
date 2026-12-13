---
title: Implement Trie (Prefix Tree)
slug: implement-trie
difficulty: Medium
order: 1
patterns: [trie, design, strings]
companies: [Amazon, Google, Microsoft, Meta, Uber]
leetcode: https://leetcode.com/problems/implement-trie-prefix-tree/
visualizer: trie-insert
---

## Problem

Design a `Trie` class with:

- `insert(word)` — add `word` to the trie.
- `search(word)` — `true` if `word` was inserted before (exact match).
- `startsWith(prefix)` — `true` if any inserted word starts with `prefix`.

## Examples

```text
Input:
  ["Trie", "insert", "search", "search", "startsWith", "insert", "search"]
  [[],     ["apple"], ["apple"], ["app"],  ["app"],      ["app"],  ["app"]]
Output:
  [null,   null,      true,      false,    true,         null,     true]
Explanation:
  insert("apple");  search("apple") → true
  search("app") → false   (only a prefix so far)
  startsWith("app") → true
  insert("app");    search("app") → true
```

```text
Input:  insert("bat"), insert("bad"), search("ba"), startsWith("ba"), search("bad"), startsWith("c")
Output: false, true, true, false
Explanation: "ba" is a shared prefix but not a word; nothing starts with "c".
```

## Constraints

- `1 <= word.length, prefix.length <= 2000`
- Only lowercase English letters.
- At most `3 * 10^4` calls in total.

## Intuition

The operations are all about **prefixes**, and each call works on one string. A hash set gives
exact `search`, but `startsWith` would need scanning every stored word.

A trie stores characters along paths, so:

- `insert` = walk the path, creating missing nodes, mark the last node as a word end.
- `startsWith` = can I walk the whole prefix path?
- `search` = can I walk the whole path **and** is the final node marked as a word end?

Both queries share the same "walk" logic → write it once.

## Approach 1: Brute Force

Keep all words in a `vector<string>` (or `unordered_set`).

- `insert`: `O(1)` amortised push.
- `search`: `O(N·L)` with a vector (or `O(L)` with a hash set).
- `startsWith`: compare the prefix with every word → `O(N·L)`.

With `3·10^4` calls and words up to 2000 chars, prefix scans become far too slow.

## Approach 2: Optimal

Node: `TrieNode* child[26]` (all `nullptr`) and `bool isEnd = false`.

1. **insert(word):** `cur = root`. For each char `c`: index `i = c - 'a'`; if `child[i]` is null,
   create a node; move `cur = child[i]`. After the loop set `cur->isEnd = true`.
2. **walk(s) helper:** `cur = root`; for each char move to the child; if missing return `nullptr`.
   Return the final node.
3. **search(word):** `node = walk(word)`; return `node != nullptr && node->isEnd`.
4. **startsWith(prefix):** return `walk(prefix) != nullptr`.
5. Destructor frees nodes recursively (good C++ hygiene).

## Dry Run

Example 1 operations. Nodes named by the prefix they represent; `*` = isEnd.

| step | call | path walked | nodes created | result | trie after |
|---|---|---|---|---|---|
| 1 | insert("apple") | root→a→p→p→l→e | a, ap, app, appl, apple | – | a-p-p-l-e* |
| 2 | search("apple") | root→a→p→p→l→e | – | node "apple", isEnd = true → **true** | same |
| 3 | search("app") | root→a→p→p | – | node "app", isEnd = false → **false** | same |
| 4 | startsWith("app") | root→a→p→p | – | node exists → **true** | same |
| 5 | insert("app") | root→a→p→p | none (all exist) | mark "app" isEnd | a-p-p*-l-e* |
| 6 | search("app") | root→a→p→p | – | isEnd = true → **true** | same |

Character-by-character for step 1 (`insert("apple")`):

| char | index c-'a' | child exists? | action | cur now |
|---|---|---|---|---|
| a | 0 | no | create | "a" |
| p | 15 | no | create | "ap" |
| p | 15 | no | create | "app" |
| l | 11 | no | create | "appl" |
| e | 4 | no | create | "apple" → set isEnd |

## Complexity

| Operation | Time | Space |
|---|---|---|
| insert | O(L) | O(L) new nodes worst case (each 26 pointers) |
| search | O(L) | O(1) |
| startsWith | O(L) | O(1) |
| Total memory | – | O(total inserted chars × 26) pointers |

`L` = length of the given word/prefix. Independent of how many words are stored.

## Edge Cases

- Searching a prefix of an inserted word → false unless that prefix was inserted itself.
- Inserting the same word twice → no new nodes; `isEnd` already true.
- Searching a word longer than any path → `walk` returns `nullptr` → false.
- `startsWith` with the full word → true.

## Follow-ups & Interview Tips

- **countWordsEqualTo / countWordsStartingWith / erase** (Implement Trie II): store `endCount`
  and `passCount` per node.
- **Wildcards `.`**: DFS into all 26 children at a dot (Add and Search Words).
- **Large alphabet:** `unordered_map<char, TrieNode*>` children.
- **Memory pool:** allocate nodes in a `vector<TrieNode>` and use indices — faster, no leaks.
- In the interview, write the `walk` helper — it shows you noticed the shared logic.

## Related Problems

- [Implement Trie II (Prefix Tree)](https://leetcode.com/problems/implement-trie-ii-prefix-tree/)
- [Design Add and Search Words Data Structure](https://leetcode.com/problems/design-add-and-search-words-data-structure/)
- [Search Suggestions System](https://leetcode.com/problems/search-suggestions-system/)
- [Word Search II](https://leetcode.com/problems/word-search-ii/)
- [Replace Words](../03-replace-words/)
