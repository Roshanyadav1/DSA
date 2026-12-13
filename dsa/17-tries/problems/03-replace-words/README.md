---
title: Replace Words
slug: replace-words
difficulty: Medium
order: 3
patterns: [trie, strings, shortest-prefix]
companies: [Uber, Amazon, Microsoft]
leetcode: https://leetcode.com/problems/replace-words/
---

## Problem

You get a dictionary of **roots** and a sentence of space-separated words. Replace every word that
has a root as a prefix with that root. If several roots are prefixes of the word, use the
**shortest** one. Words with no root stay unchanged. Return the new sentence.

## Examples

```text
Input:  dictionary = ["cat", "bat", "rat"],
        sentence   = "the cattle was rattled by the battery"
Output: "the cat was rat by the bat"
```

```text
Input:  dictionary = ["a", "b", "c"],
        sentence   = "aadsfasf absbs bbab cadsfafs"
Output: "a a b c"
```

```text
Input:  dictionary = ["ca", "cat"],
        sentence   = "cattle cab dog"
Output: "ca ca dog"
Explanation: "ca" and "cat" are both prefixes of "cattle"; the shorter "ca" wins.
```

## Constraints

- `1 <= dictionary.length <= 1000`, `1 <= dictionary[i].length <= 100`
- `1 <= sentence.length <= 10^6`
- Lowercase letters and single spaces only; no leading/trailing spaces.

## Intuition

For each word we need the **shortest dictionary word that is a prefix** of it.

Put all roots in a trie. Walk the word's characters down the trie: the **first** node with
`isEnd = true` is the shortest root. If the path breaks before any end node, no root matches.
One walk per word, at most `min(len(word), 100)` steps.

## Approach 1: Brute Force

Put roots in a hash set. For every word, try prefixes of length 1, 2, 3, … and return the first
one found in the set.

- Each prefix costs `O(k)` to build and hash → `O(L²)` per word (L = word length, capped by the
  max root length 100).
- Total `O(Σ min(L,100)²)` — passes, but the trie is cleaner and linear.

## Approach 2: Optimal

1. Build a trie from all roots (`isEnd` at the end of each root).
2. Split the sentence by spaces (`istringstream`).
3. For each word: `cur = root`; for `i = 0..len-1`:
   - `cur = cur->child[word[i]]`; if null → no root, keep the word; stop.
   - if `cur->isEnd` → replace with `word.substr(0, i + 1)`; stop.
4. Join the results with single spaces.

## Dry Run

Roots `cat, bat, rat`; sentence `the cattle was rattled by the battery`.

| word | walk | first isEnd at | output |
|---|---|---|---|
| the | t → (no child 't' at root) | – (path breaks) | the |
| cattle | c → a → t* | index 2 | **cat** |
| was | w → (missing) | – | was |
| rattled | r → a → t* | index 2 | **rat** |
| by | b → y (missing under "b") | – | by |
| the | t → (missing) | – | the |
| battery | b → a → t* | index 2 | **bat** |

Result: `"the cat was rat by the bat"`.

Character-level trace of `cattle`:

| i | char | node exists? | isEnd? | action |
|---|---|---|---|---|
| 0 | c | yes ("c") | no | continue |
| 1 | a | yes ("ca") | no | continue |
| 2 | t | yes ("cat") | **yes** | return "cat" |

## Complexity

- **Time:** `O(D)` to build the trie (D = total root characters) + `O(S)` to process the sentence
  (S = sentence length; each character visited at most once). Overall `O(D + S)`.
- **Space:** `O(26 · D)` for the trie + `O(S)` for the output.

## Edge Cases

- A root equals the whole word (`"cat"` → `"cat"`) — fine.
- Nested roots (`"ca"`, `"cat"`) → the first end hit is the shortest.
- Word shorter than any matching root (`"ca"` with root `"cat"`) → unchanged.
- Sentence of one word → no trailing space in the output.

## Follow-ups & Interview Tips

- **Longest root instead?** Keep walking and remember the last `isEnd` position.
- **Very large dictionary with long roots?** Trie is still `O(S)` for queries; a hash-set approach
  gets slower as roots grow.
- **Streaming sentence?** Process word by word; no need to store all.
- Build the answer with a single `string` and `+=` to avoid repeated allocations — matters for
  `10^6` characters.

## Related Problems

- [Implement Trie (Prefix Tree)](../01-implement-trie/)
- [Index Pairs of a String](https://leetcode.com/problems/index-pairs-of-a-string/)
- [Short Encoding of Words](https://leetcode.com/problems/short-encoding-of-words/)
- [Search Suggestions System](https://leetcode.com/problems/search-suggestions-system/)
