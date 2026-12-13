---
title: Tries – Interview Questions
type: interview
---

## Conceptual Questions

### Q1. What is a trie and when would you use one?

A tree where each edge is a character and each root-to-node path spells a prefix; nodes are
marked when a full word ends there. Use it when you need fast **prefix** operations —
autocomplete, "does any word start with…", longest/shortest dictionary prefix, word games —
all in `O(L)` time independent of the number of stored words.

### Q2. Trie vs hash set — trade-offs?

Both give `O(L)` exact lookup. A trie additionally supports prefix queries, lexicographic
traversal and longest-prefix matching. A hash set uses less memory and is simpler for pure
exact-match. Tries can use a lot of memory (26 pointers per node) and are less cache-friendly.

### Q3. Why do we need an `isEnd` flag?

Because a node can represent both a complete word and a prefix of longer words. After inserting
only `"apple"`, the node for `"app"` exists but `"app"` is not a word — `isEnd` distinguishes them.

### Q4. What is the time and space complexity of a trie?

Insert/search/startsWith: `O(L)` time. Space: `O(total characters × Σ)` with fixed arrays (Σ =
alphabet size), or `O(total characters)` with hash-map children. Worst case no prefixes are
shared, so every character is a new node.

### Q5. Array of 26 children vs hash map — which do you choose?

Array: O(1) index, simple, fastest — great for lowercase letters. Map: memory proportional to
real children, handles large or unknown alphabets (Unicode, URLs), but has hashing overhead.
Mention a sorted `map` if ordered traversal is needed.

### Q6. How do you delete a word from a trie?

Walk to the word's end node and set `isEnd = false`. Then, recursively on the way back, delete
child nodes that have no children and are not ends of other words. If you keep a pass-through
counter, decrement it along the path and delete nodes whose count hits 0.

### Q7. How do you count words with a given prefix efficiently?

Store `cnt` in each node = number of inserted words passing through it. Increment along the path
during insert. The answer for prefix `p` is `cnt` at `p`'s node (or 0 if the path doesn't exist).

### Q8. How do you implement autocomplete returning top-k suggestions?

Walk to the prefix node, then DFS in lexicographic order and stop after `k` results. For speed,
cache the top-k (by frequency or lexicographic order) at every node during insertion — answers
become `O(L)`.

### Q9. What is a binary (bitwise) trie used for?

Storing integers bit by bit (MSB first). To maximise `x XOR y`, walk from the top bit and prefer
the child with the opposite bit at each level → `O(32)` per query. Used in "Maximum XOR of Two
Numbers", XOR subarray problems.

### Q10. What is a compressed trie (radix tree / Patricia trie)?

A trie where chains of single-child nodes are merged into one edge labelled with a string. It
saves memory when there are long unshared suffixes. Used in routers (IP longest-prefix match)
and some databases/filesystems.

### Q11. Why is Word Search II faster with a trie?

Instead of running a grid DFS per word (`O(W · cells · 4^L)`), you DFS the grid once and walk
the trie simultaneously; you stop as soon as the current path is not a prefix of any word. All
words are matched in one traversal, and found words can be pruned from the trie.

## Coding Questions Asked Frequently

| Problem | Companies | Key idea |
|---|---|---|
| Implement Trie | Amazon, Google, Microsoft, Meta | child[26] + isEnd, shared walk |
| Word Search II | Amazon, Microsoft, Uber, Airbnb | Trie + grid DFS, prune |
| Design Add and Search Words | Meta, Amazon | `.` wildcard → DFS all children |
| Search Suggestions System | Amazon | Prefix node → top 3 lexicographic |
| Replace Words | Uber, Amazon | Shortest root via first `isEnd` |
| Longest Word in Dictionary | Google, Pinterest | Traverse only through end nodes |
| Maximum XOR of Two Numbers | Google, Amazon | Binary trie, greedy opposite bit |
| Palindrome Pairs | Airbnb, Google | Reverse-word trie + palindrome checks |

## How to Talk Through It

1. **Justify the trie**: "We have many prefix queries over a dictionary; a trie makes each
   query O(length) instead of scanning all words."
2. **Draw a small trie** with 3–4 words and mark end nodes — it instantly shows you understand.
3. **Define the node first** (children + flags), then write one `walk(prefix)` helper and build
   search/startsWith on top of it — clean and less code.
4. **State complexity** in terms of `L` (word length), `N` (words) and `Σ` (alphabet).
5. **Mention memory**: array vs map children, and freeing nodes in a destructor for production code.
6. **Extensions**: counts for prefix frequency, storing words at end nodes, deletion.
