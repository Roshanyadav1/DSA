---
title: "Autocomplete Feature using Trie"
number: 228
slug: 228-autocomplete-feature-using-trie
level: Hashing & Trie
visualizer: trie-insert
difficulty: Medium
patterns: [trie, dfs, strings]
link: https://leetcode.com/problems/search-suggestions-system/
---

## Problem

You are given a dictionary `products` (lowercase words) and a `searchWord` that the user types one character at a time. After each typed character, return up to **3 suggestions**: the lexicographically smallest dictionary words that start with the current prefix.

Input: `vector<string> products`, `string searchWord`. Output: `vector<vector<string>>` with one list per typed character.

## Example

```text
Input:  products = ["mobile","mouse","moneypot","monitor","mousepad"], searchWord = "mouse"
Output:
  "m"     -> ["mobile","moneypot","monitor"]
  "mo"    -> ["mobile","moneypot","monitor"]
  "mou"   -> ["mouse","mousepad"]
  "mous"  -> ["mouse","mousepad"]
  "mouse" -> ["mouse","mousepad"]
```

```text
Input:  products = ["havana"], searchWord = "tatiana"
Output: [[],[],[],[],[],[],[]]      (no word starts with "t")
```

## Approach

**Intuition:** All words with a given prefix live in the **subtree** under that prefix's node. A DFS that visits children in `a → z` order yields those words in sorted order. So the first 3 words the DFS reaches are exactly the 3 smallest, and we can stop there.

Brute force: for every prefix, scan all products, filter by prefix, sort, and take 3. That costs O(L · N · W log N). (A sort plus binary search per prefix is also a valid O(N log N + L log N) alternative.)

**Trie + ordered DFS:**

1. Insert every product into a trie, marking `isEnd` at the end of each word.
2. Walk the trie along `searchWord`, keeping a pointer `cur`. Once an edge is missing, `cur = null`, and every remaining prefix gets an empty list.
3. For each prefix node, DFS its subtree in alphabetical order, appending `prefix + path` when `isEnd` is set, and stop after 3 words.
4. Optimisation: store the top-3 words directly in each node during insert (insert in sorted order). Then each query is O(1) per character.

## Dry Run

Trie walk for `searchWord = "mouse"`:

| Typed | Node exists? | DFS order (first 3 complete words) | Suggestions |
|-------|--------------|------------------------------------|-------------|
| m | yes | mobile, moneypot, monitor | 3 found, stop |
| mo | yes | mobile, moneypot, monitor | same |
| mou | yes | mouse, mousepad | only 2 exist |
| mous | yes | mouse, mousepad | 2 |
| mouse | yes | mouse (isEnd), mousepad | 2 |

## Complexity

- **Time:** O(total chars) to build. Each prefix query is O(L + size of the DFS until 3 words are found), and the early stop keeps it small in practice.
- **Space:** O(total chars × 26) for the trie nodes.

## Edge Cases

- A prefix with no matches: return empty lists from that point on.
- Fewer than 3 matches: return what exists.
- Duplicate products: inserting twice creates the same node, so a word appears once (count it if duplicates matter).
- A prefix that is itself a word (`mouse`) must be included before its extensions.

## Tips & Tricks

- The cue is "suggestions while typing" or "top-k words with prefix". Use a trie, with DFS in child order to get sorted output.
- Keep the current node across characters. Do not restart from the root for every prefix.
- Once the walk falls off the trie, it stays off. Fill the rest with empty lists.
- Common mistake: collecting **all** words and sorting afterwards. Stop the DFS at k.
- For "top-k by popularity" instead of alphabetical order, store a small heap or sorted list of `(freq, word)` in each node.

## Interview Follow-ups

- Rank by search frequency (LeetCode 642, *Design Search Autocomplete System*).
- Support deletions or updates of word popularity.
- Scale it: shard the trie by first letter, cache hot prefixes, and precompute top-k per node.
- Fuzzy autocomplete that tolerates one typo (DFS with an edit budget).
