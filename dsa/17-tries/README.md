---
title: Tries
slug: tries
order: 17
week: "Week 15"
summary: A prefix tree that stores strings character by character so insert, search and prefix queries run in O(length of word), independent of how many words are stored.
---

## What & Why

A **trie** (pronounced "try", from re*trie*val) is a tree where each edge is a character and each
path from the root spells a prefix. Words that share a prefix share the same path.

**Analogy:** a phone's contact search. Type "Ro" and it instantly narrows to Roshan, Rohit,
Rose… It doesn't scan every contact — it walks down `R → o` and everything below that node is
a match.

Why use it instead of a hash set?

| Need | Hash set | Trie |
|---|---|---|
| Is "apple" a word? | O(L) average | O(L) |
| Any word starting with "app"? | O(N·L) scan | **O(L)** |
| All words with prefix "app" (autocomplete) | O(N·L) | O(L + output) |
| Shortest/longest prefix of a word that is in the dictionary | O(L²) hashing | **O(L)** |
| Sorted (lexicographic) iteration | sort needed | DFS gives sorted order |

Real uses: autocomplete, spell-checkers, IP routing (longest prefix match), word games
(Boggle), T9 keyboards, XOR-maximisation with a binary trie.

## Core Concepts

### Structure

Insert `"app"`, `"apple"`, `"bat"`, `"bad"`:

```
            (root)
           /      \
          a        b
          |        |
          p        a
          |       / \
          p*     t*  d*
          |
          l
          |
          e*
```

`*` = **end-of-word** flag. Without it you couldn't tell that `"app"` is a word but `"appl"`
is only a prefix.

### Node layout

```cpp
struct TrieNode {
    TrieNode* child[26] = {};   // one slot per letter 'a'..'z', nullptr if absent
    bool isEnd = false;         // a word ends exactly here
};
```

- **Array of 26**: O(1) child lookup, but 26 pointers per node (memory-heavy).
- **`unordered_map<char, TrieNode*>`**: memory proportional to actual children; good for large
  alphabets (Unicode), slightly slower.
- Optional extra fields: `count` (how many words pass through — prefix counting),
  `word` (store the full word at its end node), `index`.

### Terminology

- **Prefix node**: any node reached by walking a prefix.
- **Terminal node**: node with `isEnd = true`.
- **Depth** of a node = length of the prefix it represents.

## Operations & Complexity

`L` = length of the word/prefix, `N` = number of words, `Σ` = alphabet size (26).

| Operation | Time | Space | Notes |
|---|---|---|---|
| Insert word | O(L) | O(L·Σ) worst (new nodes) | Create missing nodes along the path |
| Search exact word | O(L) | O(1) | Walk path, then check `isEnd` |
| startsWith(prefix) | O(L) | O(1) | Walk path only |
| Count words with prefix | O(L) | O(1) | If each node stores a pass-through `count` |
| Delete word | O(L) | O(L) recursion | Unset `isEnd`, prune childless nodes |
| Autocomplete (list all with prefix) | O(L + K) | O(K) | K = total chars in output |
| Total memory | O(total chars · Σ) | | Array children; map children → O(total chars) |

## Patterns & Templates

### 1. Basic trie (insert / search / prefix)

**When:** many prefix queries over a fixed dictionary.

```cpp
struct TrieNode {
    TrieNode* child[26] = {};
    bool isEnd = false;
};

class Trie {
    TrieNode* root = new TrieNode();
public:
    void insert(const string& w) {
        TrieNode* cur = root;
        for (char c : w) {
            int i = c - 'a';
            if (!cur->child[i]) cur->child[i] = new TrieNode();
            cur = cur->child[i];
        }
        cur->isEnd = true;
    }
    TrieNode* walk(const string& s) {           // node for prefix s, or nullptr
        TrieNode* cur = root;
        for (char c : s) {
            cur = cur->child[c - 'a'];
            if (!cur) return nullptr;
        }
        return cur;
    }
    bool search(const string& w)     { auto n = walk(w); return n && n->isEnd; }
    bool startsWith(const string& p) { return walk(p) != nullptr; }
};
```

**Example:** insert "apple"; `search("app")` → false; `startsWith("app")` → true.

### 2. Shortest-prefix replacement (walk until first `isEnd`)

**When:** "replace each word with its shortest root", "find the first dictionary prefix".

```cpp
string shortestRoot(TrieNode* root, const string& w) {
    TrieNode* cur = root;
    for (int i = 0; i < (int)w.size(); i++) {
        cur = cur->child[w[i] - 'a'];
        if (!cur) return w;                     // no root is a prefix
        if (cur->isEnd) return w.substr(0, i + 1);
    }
    return w;
}
```

**Example:** roots `{cat, bat, rat}`, word `"cattle"` → `"cat"`.

### 3. DFS over the trie (collect / build words)

**When:** autocomplete, longest word built one char at a time, lexicographic order.

```cpp
void collect(TrieNode* node, string& path, vector<string>& out) {
    if (node->isEnd) out.push_back(path);
    for (int i = 0; i < 26; i++)
        if (node->child[i]) {
            path.push_back('a' + i);
            collect(node->child[i], path, out);
            path.pop_back();                    // backtrack
        }
}
```

**Example:** words `{app, apple, apt}`, prefix `"ap"` → `[app, apple, apt]` (sorted for free).

### 4. Prefix counting

**When:** "how many words start with X", "sum of prefix scores".

```cpp
// in insert: after moving to child, do cur->cnt++;
// countPrefix(p) = walk(p) ? walk(p)->cnt : 0
```

### 5. Binary trie (bitwise)

**When:** "maximum XOR of two numbers", "XOR queries". Insert numbers bit by bit from bit 31 down
to 0; to maximise XOR with `x`, at each level prefer the child with the **opposite** bit.

```cpp
struct BNode { BNode* c[2] = {}; };
void insertNum(BNode* r, int x) {
    for (int b = 31; b >= 0; b--) {
        int bit = (x >> b) & 1;
        if (!r->c[bit]) r->c[bit] = new BNode();
        r = r->c[bit];
    }
}
int maxXor(BNode* r, int x) {
    int res = 0;
    for (int b = 31; b >= 0; b--) {
        int want = 1 - ((x >> b) & 1);          // opposite bit gives a 1 in the XOR
        if (r->c[want]) { res |= (1 << b); r = r->c[want]; }
        else r = r->c[1 - want];
    }
    return res;
}
```

**Example:** `[3, 10, 5, 25, 2, 8]` → max XOR = `5 ^ 25 = 28`.

## Common Pitfalls

- **Forgetting `isEnd`** → `search("app")` returns true after inserting only `"apple"`.
- **Confusing search vs startsWith** — search needs `isEnd`, startsWith doesn't.
- **Uninitialised child pointers** — always `= {}` / `nullptr`, otherwise garbage pointers crash.
- **Index math** — `c - 'a'` assumes lowercase; uppercase/digits need a bigger alphabet or a map.
- **Memory leaks** — in long-running code, free nodes in a destructor (LeetCode doesn't care, but
  mention it). Or allocate nodes from a `vector` pool.
- **Recursion depth** when deleting very long words — usually fine (L ≤ 2000).
- **Using a trie when a hash set suffices** — exact-match only? A hash set is simpler.

## Problems in this Topic

- [01 – Implement Trie (Prefix Tree)](./problems/01-implement-trie/) — the core insert / search / startsWith.
- [02 – Longest Word in Dictionary](./problems/02-longest-word-in-dictionary/) — DFS/BFS only through end-of-word nodes.
- [03 – Replace Words](./problems/03-replace-words/) — walk each word until the first root ends.

## Checklist

- [ ] I can draw the trie for a small set of words, marking end-of-word nodes.
- [ ] I can implement insert, search and startsWith from memory in under 10 minutes.
- [ ] I can explain why a trie beats a hash set for prefix queries.
- [ ] I can choose between `child[26]` and `unordered_map` children.
- [ ] I can add a pass-through counter to answer "how many words start with p".
- [ ] I can DFS a trie to list words in lexicographic order.
- [ ] I can build a binary trie for maximum-XOR problems.
- [ ] I can state time and space complexity in terms of word length and alphabet size.
