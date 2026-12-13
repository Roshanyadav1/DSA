---
title: Tries – Practice Set
type: practice
---

## Easy

| # | Problem | Pattern | Link | Hint |
|---|---|---|---|---|
| 1 | Longest Common Prefix | Trie / scan | https://leetcode.com/problems/longest-common-prefix/ | Walk the trie while a node has exactly one child and isn't an end |
| 2 | Counting Words With a Given Prefix | Prefix walk | https://leetcode.com/problems/counting-words-with-a-given-prefix/ | Simple `startsWith` per word, or a trie with counts |
| 3 | Check If a Word Occurs As a Prefix of Any Word in a Sentence | Prefix check | https://leetcode.com/problems/check-if-a-word-occurs-as-a-prefix-of-any-word-in-a-sentence/ | Compare prefix of each word |
| 4 | Index Pairs of a String | Trie from every start | https://leetcode.com/problems/index-pairs-of-a-string/ | From each i, walk trie and record ends |
| 5 | Trie Insert and Search (GFG) | Basic trie | https://www.geeksforgeeks.org/problems/trie-insert-and-search0651/1 | child[26] + isEnd |

## Medium

| # | Problem | Pattern | Link | Hint |
|---|---|---|---|---|
| 1 | Implement Trie (Prefix Tree) | Basic trie | https://leetcode.com/problems/implement-trie-prefix-tree/ | Shared `walk()` helper |
| 2 | Longest Word in Dictionary | DFS on trie | https://leetcode.com/problems/longest-word-in-dictionary/ | Only descend into end-of-word nodes |
| 3 | Replace Words | Shortest prefix | https://leetcode.com/problems/replace-words/ | Stop at the first `isEnd` |
| 4 | Design Add and Search Words Data Structure | Trie + DFS wildcard | https://leetcode.com/problems/design-add-and-search-words-data-structure/ | `.` branches into all children |
| 5 | Search Suggestions System | Trie / sort + binary search | https://leetcode.com/problems/search-suggestions-system/ | Store up to 3 words per node |
| 6 | Maximum XOR of Two Numbers in an Array | Binary trie | https://leetcode.com/problems/maximum-xor-of-two-numbers-in-an-array/ | Prefer opposite bit |
| 7 | Map Sum Pairs | Trie with values | https://leetcode.com/problems/map-sum-pairs/ | Store delta sums on the path |
| 8 | Implement Trie II (Prefix Tree) | Counting trie | https://leetcode.com/problems/implement-trie-ii-prefix-tree/ | `passCount` and `endCount` per node |

## Hard

| # | Problem | Pattern | Link | Hint |
|---|---|---|---|---|
| 1 | Word Search II | Trie + grid backtracking | https://leetcode.com/problems/word-search-ii/ | Build trie of words, DFS grid; prune found words |
| 2 | Palindrome Pairs | Trie of reversed words | https://leetcode.com/problems/palindrome-pairs/ | Check palindromic remainders |
| 3 | Concatenated Words | Trie + DP | https://leetcode.com/problems/concatenated-words/ | Word break using shorter words |
| 4 | Stream of Characters | Reversed trie | https://leetcode.com/problems/stream-of-characters/ | Insert reversed words, scan stream backwards |
| 5 | Maximum XOR With an Element From Array | Offline binary trie | https://leetcode.com/problems/maximum-xor-with-an-element-from-array/ | Sort queries by limit, insert incrementally |
| 6 | Prefix and Suffix Search | Trie of `suffix#word` | https://leetcode.com/problems/prefix-and-suffix-search/ | Insert every suffix + '#' + word |

## Revision Plan

| Day | What to do |
|---|---|
| Day 1 | Implement Trie from scratch twice (array children, then map children). Solve Longest Word in Dictionary and Replace Words. |
| Day 3 | Re-implement Trie from memory in < 10 min. Solve Add and Search Words + Search Suggestions System. |
| Day 7 | Binary trie: Maximum XOR. Then Word Search II — focus on pruning. |
| Day 21 | Hard set: Palindrome Pairs, Concatenated Words, Stream of Characters. Re-explain all 5 template patterns from the README. |
