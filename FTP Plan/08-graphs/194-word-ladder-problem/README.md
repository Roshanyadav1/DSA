---
title: "Word ladder problem"
number: 194
slug: 194-word-ladder-problem
level: Intermediate
difficulty: Hard
patterns: [bfs, implicit-graph, hashing]
link: https://leetcode.com/problems/word-ladder/
---

## Problem

Given `beginWord`, `endWord` and a dictionary `wordList`, find the length of the shortest
transformation sequence from `beginWord` to `endWord` where each step changes **exactly one letter**
and every intermediate word (and `endWord`) is in `wordList`. The length counts words, including
both ends. Return `0` if no sequence exists.

- **Input:** `beginWord`, `endWord`, `vector<string> wordList`
- **Output:** number of words in the shortest sequence, or `0`

## Example

```text
Input:  begin = "hit", end = "cog",
        wordList = ["hot","dot","dog","lot","log","cog"]
Output: 5      hit -> hot -> dot -> dog -> cog

Input:  same, but wordList without "cog"
Output: 0
```

## Approach

Words are nodes; two words are connected if they differ in one letter. Every step costs 1, so the
shortest sequence is a **BFS** shortest path in this implicit graph. Instead of comparing every pair
of words (O(N²·L)), generate neighbours on the fly: change each position to `'a'..'z'` and check
the dictionary set.

1. Put `wordList` into a hash set; if `endWord` is missing, return 0.
2. BFS from `beginWord` with `steps = 1`.
3. For each word in the current level, try all `L × 26` one-letter changes. If the result is
   `endWord`, return `steps + 1`. If it is in the set, **erase it** (visited) and push it.
4. After each level, `steps++`. If the queue empties, return 0.

## Dry Run

| Level (steps) | Words in queue | New words found |
|---|---|---|
| 1 | hit | hot |
| 2 | hot | dot, lot |
| 3 | dot, lot | dog, log |
| 4 | dog, log | cog = end, return 5 |

## Complexity

- **Time:** O(N · L · 26), each of the N words is expanded once with L·26 candidate strings
  (O(N·L²·26) counting string building/hashing).
- **Space:** O(N · L), the dictionary set and the queue.

## Edge Cases

- `endWord` not in the list: 0 immediately.
- `beginWord` one letter away from `endWord`: answer 2.
- `beginWord` need not be in the list.
- No path exists: queue drains, return 0.

## Tips & Tricks

- "Minimum number of single changes to transform A into B" means BFS on an implicit graph.
- Erase words from the set when you push them; that is your visited array.
- Generate neighbours by trying 26 letters per position, not by comparing word pairs.
- Bidirectional BFS (expand the smaller frontier) is a big speed-up in practice.

## Interview Follow-ups

- Word Ladder II (LC 126): return all shortest sequences (BFS for parents + DFS backtrack).
- Minimum Genetic Mutation (LC 433): same idea with alphabet `ACGT`.
- Open the Lock (LC 752): BFS over 4-digit states.
