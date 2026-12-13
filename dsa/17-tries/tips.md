---
title: Tries – Tips & Tricks
type: tips
---

## Tips & Tricks

1. **Use when there are many words and you query by prefix.** Autocomplete, prefix counts, word search on a board, replacing words with their roots.
2. **Node.** `Node* child[26]; bool isEnd;` (or `unordered_map<char, Node*>` for large alphabets).
3. **search vs startsWith.** They walk the same path. `search` additionally checks `isEnd` at the end.
4. **Store extra info in nodes.** Keep a count of words passing through a node, or store the full word at the end node, to answer queries faster.
5. **Replace words.** Walk down the trie and stop at the **first** `isEnd`. That's the shortest root.
6. **Complexity.** Insert and search are O(word length), independent of how many words are stored.

> 💡 See also: [General problem-solving tips](../../guides/TIPS_AND_TRICKS.md)
