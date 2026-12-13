---
title: Miscellaneous
slug: miscellaneous
order: 10
summary: Hashing and tries, greedy scheduling, and design and union-find problems that tie the earlier sections together.
---

## Overview

This last section mixes the "toolbox" topics interviewers like to use as finishers. You either build a data structure from scratch, or you recognise that a short greedy or stack-based routine beats a heavier algorithm.

- **Hashing & Trie:** build a hash map (buckets and chaining), a prefix tree, and prefix-driven queries (autocomplete, buildable words), plus the two-heaps running median.
- **Greedy & Scheduling:** sort by the right key and commit (custom comparators, earliest finish, max profit in the latest slot, sweep lines, circular resets), and the Josephus recurrence.
- **System Design & DSU:** class design with the right internal structures (heap merge for feeds, deque plus set for a snake, counters for parking), Union-Find with Kruskal's MST, multi-source BFS, and stack-based parsing and monotonic stacks.

## Problems

| # | Problem | Level | Difficulty | Pattern | Animated |
|---|---------|-------|------------|---------|----------|
| 226 | [Implement HashMap](./226-implement-hashmap/) | Hashing & Trie | Easy | hashing, separate-chaining | |
| 227 | [Implement Trie (Prefix Tree)](./227-implement-trie/) | Hashing & Trie | Medium | trie | ▶ |
| 228 | [Autocomplete Feature using Trie](./228-autocomplete-feature-using-trie/) | Hashing & Trie | Medium | trie, dfs | ▶ |
| 229 | [Longest Word with Prefixes](./229-longest-word-with-prefixes/) | Hashing & Trie | Medium | trie, dfs | |
| 230 | [Median from Data Stream](./230-median-from-data-stream/) | Hashing & Trie | Hard | two-heaps | |
| 231 | [Largest Number formed from Array](./231-largest-number-formed-from-array/) | Greedy & Scheduling | Medium | greedy, custom-sort | |
| 232 | [Minimum Platforms Problem](./232-minimum-platforms-problem/) | Greedy & Scheduling | Medium | sorting, two-pointers | |
| 233 | [Job Sequencing Problem](./233-job-sequencing-problem/) | Greedy & Scheduling | Medium | greedy, disjoint-set | |
| 234 | [Activity Selection Problem](./234-activity-selection-problem/) | Greedy & Scheduling | Easy | greedy, intervals | |
| 235 | [Minimum Difference Pair](./235-minimum-difference-pair/) | Greedy & Scheduling | Easy | sorting, adjacent-scan | |
| 236 | [Gas Station Problem](./236-gas-station-problem/) | Greedy & Scheduling | Medium | greedy, prefix-sum | |
| 237 | [Josephus Problem](./237-josephus-problem/) | Greedy & Scheduling | Medium | recursion, math | |
| 238 | [Design Twitter](./238-design-twitter/) | System Design & DSU | Medium | design, heap, k-way-merge | |
| 239 | [Design Snake Game](./239-design-snake-game/) | System Design & DSU | Medium | design, deque, hashing | |
| 240 | [Design Parking System](./240-design-parking-system/) | System Design & DSU | Easy | design, counting | |
| 241 | [Implement Disjoint Set Union (DSU)](./241-implement-disjoint-set-union/) | System Design & DSU | Medium | union-find | ▶ |
| 242 | [Kruskal’s Algorithm with DSU](./242-kruskals-algorithm-with-dsu/) | System Design & DSU | Medium | union-find, minimum-spanning-tree | ▶ |
| 243 | [Rotten Oranges (Graph BFS variation)](./243-rotten-oranges/) | System Design & DSU | Medium | multi-source-bfs, grid | ▶ |
| 244 | [Decode String Problem](./244-decode-string-problem/) | System Design & DSU | Medium | stack, strings | |
| 245 | [Daily Temperatures Problem](./245-daily-temperatures-problem/) | System Design & DSU | Medium | monotonic-stack | |

## Study Order & Tips

**Suggested order:**

1. Build the structures first: **226 → 227 → 241**. HashMap, Trie and DSU come back in many other problems.
2. Apply them: **228 → 229** (trie queries), **242 → 233** (DSU in Kruskal's and in slot finding).
3. Greedy warm-ups: **235 → 234 → 232 → 236 → 231**, then **237** (recurrence thinking).
4. Stacks, BFS and heaps: **245 → 244 → 243 → 230**.
5. Design finishers: **240 → 239 → 238**.

**Tips:**

- For any "implement X" question, state the core operations, pick the structure that makes each one O(1) or O(log n), and then code it.
- Tries: write one `walk()` helper and reuse it. `isEnd` separates "is a word" from "is a prefix".
- Greedy only works with the **right sort key**: finish time (activities), profit (jobs), `a+b > b+a` (largest number). Back it with a one-line exchange argument.
- DSU = path compression + union by size. `unite()` returning `false` means "cycle" (Kruskal's, redundant edges).
- Interval overlap counts (platforms, meeting rooms): sort the starts and ends separately and sweep.
- Multi-source BFS: enqueue **all** sources first and process level by level to count time.
- Monotonic stack: store **indices**. Use a decreasing stack for "next greater" and an increasing one for "next smaller".
- Design problems: keep a global timestamp for ordering, use a heap for top-k merges, and remove the tail *before* checking collisions in the snake.
