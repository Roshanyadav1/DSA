---
title: DSA + System Design Roadmap
summary: A 20-week plan that takes you from programming foundations through every core DSA pattern, then interleaves system design building blocks, case studies, and mock interviews.
---

# DSA + System Design Roadmap (20 Weeks)

This roadmap walks through every topic folder in [`../dsa/`](../dsa/) in order, then from Week 8 onward interleaves the chapters in [`../system-design/`](../system-design/). By Week 20 you will have solved every problem in the repo at least twice, studied 23 system design chapters, and done several full mock interviews.

**Time commitment**: ~2 hours on weekdays, ~3-4 hours on one weekend day. If you have less time, stretch each week to 1.5 weeks rather than skipping the review days.

## How to Use This Roadmap

1. Each week lists **goals**, **topics** (with links), **problems**, a **daily routine**, and a **weekly review / mock**.
2. For each DSA topic folder, follow this order: `README.md` (theory) → the problems in `problems/` → `practice.md` (extra problems) → `interview.md` (questions to answer out loud).
3. For system design, read the chapter, then explain it out loud in 5 minutes without notes, then answer the chapter's *Interview Questions* section.
4. Tick the boxes in the [Progress Tracker](#progress-tracker) as you go.

## How to Study a Problem

Use the same method for every problem. The goal is not to "have seen" a solution but to be able to **reproduce the reasoning** under pressure.

| Step | Time | What to do |
|---|---|---|
| 1. Read and restate | 3 min | Restate the problem in your own words. Write 2 examples, including an edge case. Note constraints (n ≤ 10^5 → need O(n log n) or better). |
| 2. Attempt | **25 min max** | Brute force first, state its complexity, then look for the pattern. Write code even if it's not optimal. |
| 3. Hints | 10 min | Still stuck? Read only the **Intuition** section of the problem README. Try again. |
| 4. Solution | 15 min | Read the full approach and `solution.cpp`. Trace the **Dry Run** table by hand. |
| 5. Re-implement | 10 min | Close the solution. Write it from scratch. Compile and run. |
| 6. Log it | 2 min | Record in your notes: pattern, key insight in one sentence, mistake you made. |
| 7. **Re-solve after 3 days** | 15 min | Solve again from a blank file without hints. Can't? Reset and repeat in 3 more days. |
| 8. Spaced review | — | Re-solve on day 7 and day 21 (see each topic's Revision Plan in `practice.md`). |

Rules of thumb:

- Never spend more than ~45 minutes stuck on one problem before reading the solution – struggle is useful, but only up to a point.
- Always say the **time and space complexity** out loud before coding.
- Keep a **mistake journal**: off-by-one errors, missed edge cases, wrong pattern recognition. Review it weekly.
- Mark each problem: ✅ solved alone, 🟡 needed hints, ❌ needed solution. Every 🟡 and ❌ goes on the 3-day re-solve list.

## How to Study a System Design Chapter

1. Read the chapter once fully.
2. Redraw the main diagram from memory.
3. Explain the chapter out loud in 5 minutes (record yourself).
4. Answer each *Interview Questions* item without looking.
5. For case studies: **attempt the design yourself first** with a 45-minute timer using the [interview framework](../system-design/23-interview-framework.md), then read the chapter and diff your design.

## Daily Routine Template

| Day | Phase 1 (Weeks 1-7) DSA only | Phase 2-3 (Weeks 8-16) DSA + SD | Phase 4 (Weeks 17-20) Interview mode |
|---|---|---|---|
| Mon | 1 concept + 3 problems | 1 concept + 2 problems + 30 min SD | 2 mixed problems (timed) + SD case study attempt |
| Tue | 3 problems | 2 problems + SD chapter reading | 2 mixed problems + read case study chapter |
| Wed | 1 concept + 3 problems | 1 concept + 2 problems + 30 min SD | 2 mixed problems + SD deep-dive practice |
| Thu | 3 problems + re-solve list | 2 problems + re-solve list | 2 problems + re-solve list |
| Fri | 3 problems from `practice.md` | 2 problems + SD interview questions | Mock coding interview (45 min) |
| Sat | Weekly review + mock | Weekly review + mock | Mock system design interview (45 min) |
| Sun | Rest / catch-up | Rest / catch-up | Rest / catch-up |

---

## Phase 1 – Foundations and Linear Patterns (Weeks 1-7)

### Week 1 – Foundations and Arrays I

**Goals**: Comfortable with C++ basics, complexity analysis, loops and recursion; understand how arrays are laid out in memory.

**Topics**: [00 Foundations](../dsa/00-foundations/), [01 Arrays](../dsa/01-arrays/) (first half)

**Problems**:
- [ ] [Count Digits](../dsa/00-foundations/problems/01-count-digits/)
- [ ] [Reverse Integer](../dsa/00-foundations/problems/05-reverse-integer/)
- [ ] [Check Prime](../dsa/00-foundations/problems/02-check-prime/)
- [ ] [GCD (Euclid)](../dsa/00-foundations/problems/03-gcd-euclid/)
- [ ] [Fibonacci (Recursion)](../dsa/00-foundations/problems/04-fibonacci-recursion/)
- [ ] [Maximum Subarray](../dsa/01-arrays/problems/04-maximum-subarray/)
- [ ] [Range Sum Query](../dsa/01-arrays/problems/01-range-sum-query/)
- [ ] [Rotate Array](../dsa/01-arrays/problems/05-rotate-array/)

**Daily routine**: 1 concept + 3 problems (Mon/Wed concepts: Big-O and recursion basics; arrays and prefix sums).

**Weekly review**: Re-solve Maximum Subarray and Range Sum Query from scratch. Write the Big-O of every problem this week from memory. Answer 5 questions from [arrays interview.md](../dsa/01-arrays/interview.md) out loud.

### Week 2 – Arrays II and Strings

**Goals**: Master in-place array manipulation, interval merging, and basic string processing.

**Topics**: [01 Arrays](../dsa/01-arrays/) (second half), [02 Strings](../dsa/02-strings/)

**Problems**:
- [ ] [Merge Intervals](../dsa/01-arrays/problems/06-merge-intervals/)
- [ ] [Move Zeroes](../dsa/01-arrays/problems/02-move-zeroes/)
- [ ] [Best Time to Buy and Sell Stock](../dsa/01-arrays/problems/03-best-time-to-buy-sell-stock/)
- [ ] [Valid Palindrome](../dsa/02-strings/problems/01-valid-palindrome/)
- [ ] [Valid Anagram](../dsa/02-strings/problems/02-valid-anagram/)
- [ ] [Longest Common Prefix](../dsa/02-strings/problems/03-longest-common-prefix/)
- [ ] [Reverse Words in a String](../dsa/02-strings/problems/04-reverse-words-in-string/)
- [ ] [String Compression](../dsa/02-strings/problems/05-string-compression/)
- [ ] 3 Easy problems from [arrays practice.md](../dsa/01-arrays/practice.md)

**Daily routine**: 1 concept + 3 problems.

**Weekly review**: 30-minute timed set: 1 array + 1 string problem you haven't seen (from `practice.md`). Re-solve all 🟡/❌ problems from Week 1.

### Week 3 – Hashing

**Goals**: Recognize "have I seen this before?" and "count frequencies" problems; use prefix sum + hash map.

**Topics**: [03 Hashing](../dsa/03-hashing/)

**Problems**:
- [ ] [Two Sum](../dsa/03-hashing/problems/01-two-sum/)
- [ ] [Contains Duplicate](../dsa/03-hashing/problems/02-contains-duplicate/)
- [ ] [Group Anagrams](../dsa/03-hashing/problems/03-group-anagrams/)
- [ ] [Longest Consecutive Sequence](../dsa/03-hashing/problems/04-longest-consecutive-sequence/)
- [ ] [Subarray Sum Equals K](../dsa/03-hashing/problems/05-subarray-sum-equals-k/)
- [ ] 4 Medium problems from [hashing practice.md](../dsa/03-hashing/practice.md)

**Daily routine**: 1 concept (hash tables, collisions, unordered_map vs map) + 3 problems.

**Weekly review**: Explain how a hash map works internally (buckets, load factor, rehashing). Mock: a peer gives you Two Sum and Subarray Sum Equals K back-to-back, 40 minutes total, talking out loud.

### Week 4 – Two Pointers and Sliding Window

**Goals**: Identify sorted-array pair problems and contiguous-subarray problems; master fixed and variable windows.

**Topics**: [04 Two Pointers](../dsa/04-two-pointers/), [05 Sliding Window](../dsa/05-sliding-window/)

**Problems**:
- [ ] [Two Sum II (Sorted)](../dsa/04-two-pointers/problems/02-two-sum-ii-sorted/)
- [ ] [Container With Most Water](../dsa/04-two-pointers/problems/03-container-with-most-water/)
- [ ] [3Sum](../dsa/04-two-pointers/problems/04-three-sum/)
- [ ] [Remove Duplicates from Sorted Array](../dsa/04-two-pointers/problems/01-remove-duplicates-sorted-array/)
- [ ] [Trapping Rain Water](../dsa/04-two-pointers/problems/05-trapping-rain-water/)
- [ ] [Max Sum Subarray of Size K](../dsa/05-sliding-window/problems/01-max-sum-subarray-size-k/)
- [ ] [Longest Substring Without Repeating Characters](../dsa/05-sliding-window/problems/02-longest-substring-without-repeating/)
- [ ] [Minimum Size Subarray Sum](../dsa/05-sliding-window/problems/03-minimum-size-subarray-sum/)
- [ ] [Permutation in String](../dsa/05-sliding-window/problems/04-permutation-in-string/)
- [ ] [Sliding Window Maximum](../dsa/05-sliding-window/problems/05-sliding-window-maximum/)

**Daily routine**: 1 concept + 3 problems (this is a heavy week; use Sunday for catch-up if needed).

**Weekly review**: Write the variable-size window template from memory. Timed mock (45 min): one Medium two-pointer + one Medium sliding-window problem from `practice.md`.

### Week 5 – Sorting

**Goals**: Implement the classic sorts, know their complexities and stability, and use sorting as a preprocessing step.

**Topics**: [06 Sorting](../dsa/06-sorting/)

**Problems**:
- [ ] [Bubble Sort](../dsa/06-sorting/problems/01-bubble-sort/)
- [ ] [Insertion Sort](../dsa/06-sorting/problems/02-insertion-sort/)
- [ ] [Merge Sort](../dsa/06-sorting/problems/03-merge-sort/)
- [ ] [Quick Sort](../dsa/06-sorting/problems/04-quick-sort/)
- [ ] [Sort Colors](../dsa/06-sorting/problems/05-sort-colors/)
- [ ] 3 problems from [sorting practice.md](../dsa/06-sorting/practice.md)

**Daily routine**: 1 concept + 3 problems.

**Weekly review**: Write merge sort and quick sort from scratch in under 10 minutes each. Fill a table of best/avg/worst/space/stable for all sorts from memory.

### Week 6 – Binary Search

**Goals**: Write bug-free binary search; apply "binary search on the answer".

**Topics**: [07 Binary Search](../dsa/07-binary-search/)

**Problems**:
- [ ] [Binary Search](../dsa/07-binary-search/problems/01-binary-search/)
- [ ] [First and Last Position](../dsa/07-binary-search/problems/02-first-last-position/)
- [ ] [Search in Rotated Sorted Array](../dsa/07-binary-search/problems/03-search-rotated-sorted-array/)
- [ ] [Find Peak Element](../dsa/07-binary-search/problems/04-find-peak-element/)
- [ ] [Koko Eating Bananas](../dsa/07-binary-search/problems/05-koko-eating-bananas/)
- [ ] 4 problems from [binary search practice.md](../dsa/07-binary-search/practice.md)

**Daily routine**: 1 concept + 3 problems.

**Weekly review**: Re-solve every Week 3-4 problem marked 🟡/❌. Explain lower_bound vs upper_bound with an example. Cumulative mock: 2 random problems from Weeks 1-5 in 45 minutes.

### Week 7 – Recursion and Backtracking

**Goals**: Think in recursion trees; use the choose → explore → un-choose template.

**Topics**: [08 Recursion & Backtracking](../dsa/08-recursion-backtracking/)

**Problems**:
- [ ] [Subsets](../dsa/08-recursion-backtracking/problems/01-subsets/)
- [ ] [Permutations](../dsa/08-recursion-backtracking/problems/02-permutations/)
- [ ] [Combination Sum](../dsa/08-recursion-backtracking/problems/03-combination-sum/)
- [ ] [N-Queens](../dsa/08-recursion-backtracking/problems/05-n-queens/)
- [ ] [Word Search](../dsa/08-recursion-backtracking/problems/04-word-search/)
- [ ] 3 problems from [backtracking practice.md](../dsa/08-recursion-backtracking/practice.md)

**Daily routine**: 1 concept + 3 problems. Draw the recursion tree for every problem before coding.

**Weekly review – Phase 1 checkpoint**: 90-minute mock: 3 unseen Medium problems from Weeks 1-7 `practice.md` files. Score yourself: pattern identified in < 5 min? Correct code? Complexity stated?

---

## Phase 2 – Linked Structures, Trees, and SD Fundamentals (Weeks 8-12)

From here on, each week adds **system design** reading (about 30 minutes per weekday, plus the weekend).

### Week 8 – Linked Lists, Stacks & Queues + SD Fundamentals I

**Goals**: Pointer manipulation without bugs; monotonic stacks. Start system design with the overall method and scalability.

**Topics**: [09 Linked List](../dsa/09-linked-list/), [10 Stack & Queue](../dsa/10-stack-queue/)
**System design**: [How to Approach System Design](../system-design/01-how-to-approach-system-design.md), [Scalability](../system-design/02-scalability.md)

**Problems**:
- [ ] [Reverse Linked List](../dsa/09-linked-list/problems/01-reverse-linked-list/)
- [ ] [Linked List Cycle](../dsa/09-linked-list/problems/02-linked-list-cycle/)
- [ ] [Merge Two Sorted Lists](../dsa/09-linked-list/problems/03-merge-two-sorted-lists/)
- [ ] [Middle of the Linked List](../dsa/09-linked-list/problems/04-middle-of-linked-list/)
- [ ] [Remove Nth Node From End](../dsa/09-linked-list/problems/05-remove-nth-node-from-end/)
- [ ] [Valid Parentheses](../dsa/10-stack-queue/problems/01-valid-parentheses/)
- [ ] [Next Greater Element](../dsa/10-stack-queue/problems/02-next-greater-element/)
- [ ] [Min Stack](../dsa/10-stack-queue/problems/04-min-stack/)
- [ ] [Daily Temperatures](../dsa/10-stack-queue/problems/05-daily-temperatures/)
- [ ] [Implement Queue Using Stacks](../dsa/10-stack-queue/problems/03-implement-queue-using-stacks/)

**Daily routine**: 1 concept + 2 problems + 30 min system design.

**Weekly review**: Re-solve Reverse Linked List iteratively and recursively. SD: explain vertical vs horizontal scaling and statelessness in 3 minutes.

### Week 9 – Trees + Estimation

**Goals**: Master DFS (pre/in/post) and BFS on trees; do back-of-the-envelope math fluently.

**Topics**: [11 Trees](../dsa/11-trees/)
**System design**: [Latency, Throughput & Estimation](../system-design/03-latency-throughput-estimation.md)

**Problems**:
- [ ] [Binary Tree Traversals](../dsa/11-trees/problems/01-binary-tree-traversals/)
- [ ] [Level Order Traversal](../dsa/11-trees/problems/05-level-order-traversal/)
- [ ] [Maximum Depth](../dsa/11-trees/problems/02-maximum-depth/)
- [ ] [Invert Binary Tree](../dsa/11-trees/problems/03-invert-binary-tree/)
- [ ] [Diameter of Binary Tree](../dsa/11-trees/problems/04-diameter-of-binary-tree/)
- [ ] [Lowest Common Ancestor](../dsa/11-trees/problems/06-lowest-common-ancestor/)

**Daily routine**: 1 concept + 2 problems + 30 min SD (memorize the latency numbers table).

**Weekly review**: Estimation drill: compute QPS, storage, and bandwidth for 3 products (a photo app, a chat app, a URL shortener) in 5 minutes each. Mock: 2 tree problems in 40 minutes.

### Week 10 – BST and Heaps + CAP and Consistency

**Goals**: Use BST ordering and heaps for top-K / streaming problems; understand consistency trade-offs.

**Topics**: [12 Binary Search Tree](../dsa/12-binary-search-tree/), [13 Heaps](../dsa/13-heaps/)
**System design**: [CAP & PACELC](../system-design/04-cap-and-pacelc.md), [Consistency Models](../system-design/05-consistency-models.md)

**Problems**:
- [ ] [Insert into a BST](../dsa/12-binary-search-tree/problems/01-insert-into-bst/)
- [ ] [Validate BST](../dsa/12-binary-search-tree/problems/02-validate-bst/)
- [ ] [Kth Smallest in BST](../dsa/12-binary-search-tree/problems/03-kth-smallest-in-bst/)
- [ ] [LCA of BST](../dsa/12-binary-search-tree/problems/04-lca-of-bst/)
- [ ] [Kth Largest Element](../dsa/13-heaps/problems/01-kth-largest-element/)
- [ ] [Top K Frequent Elements](../dsa/13-heaps/problems/02-top-k-frequent-elements/)
- [ ] [Merge K Sorted Lists](../dsa/13-heaps/problems/03-merge-k-sorted-lists/)
- [ ] [Find Median from Data Stream](../dsa/13-heaps/problems/04-find-median-from-data-stream/)

**Daily routine**: 1 concept + 2 problems + 30 min SD.

**Weekly review**: Explain CAP with a 2-node partition example on paper. Classify 5 features (payments, likes, chat, inventory, profile) as needing strong or eventual consistency. Mock: Merge K Sorted Lists + Find Median in 45 minutes.

### Week 11 – Graphs I + DNS, CDN, Load Balancing

**Goals**: BFS/DFS on graphs and grids, connected components; understand the edge of a web system.

**Topics**: [14 Graphs](../dsa/14-graphs/) (traversals)
**System design**: [DNS & CDN](../system-design/06-dns-and-cdn.md), [Load Balancing](../system-design/07-load-balancing.md)

**Problems**:
- [ ] [BFS Traversal](../dsa/14-graphs/problems/01-bfs-traversal/)
- [ ] [DFS Traversal](../dsa/14-graphs/problems/02-dfs-traversal/)
- [ ] [Number of Islands](../dsa/14-graphs/problems/03-number-of-islands/)
- [ ] [Clone Graph](../dsa/14-graphs/problems/06-clone-graph/)
- [ ] 3 problems from [graphs practice.md](../dsa/14-graphs/practice.md)

**Daily routine**: 1 concept + 2 problems + 30 min SD.

**Weekly review**: Explain "what happens when you type a URL" end to end, including DNS, CDN, LB. Mock: Number of Islands + one unseen grid BFS problem.

### Week 12 – Graphs II + Caching

**Goals**: Topological sort, shortest paths (Dijkstra); deep understanding of caching.

**Topics**: [14 Graphs](../dsa/14-graphs/) (topological sort, Dijkstra)
**System design**: [Caching](../system-design/08-caching.md)

**Problems**:
- [ ] [Course Schedule](../dsa/14-graphs/problems/04-course-schedule/)
- [ ] [Network Delay Time](../dsa/14-graphs/problems/05-network-delay-time/)
- [ ] LRU Cache (LeetCode 146) – connects DSA (hash map + doubly linked list) to caching
- [ ] 3 problems from [graphs practice.md](../dsa/14-graphs/practice.md)

**Daily routine**: 1 concept + 2 problems + 30 min SD.

**Weekly review – Phase 2 checkpoint**: Coding mock: 2 unseen Medium problems (trees/graphs/heaps) in 45 minutes. SD mini-mock (20 min): "Add caching to a product catalog service" – strategy, eviction, invalidation, stampede protection.

---

## Phase 3 – Dynamic Programming, Advanced Topics, and SD Building Blocks (Weeks 13-16)

### Week 13 – Dynamic Programming I + Databases, Replication & Sharding

**Goals**: Recognize overlapping subproblems; go from recursion → memoization → tabulation. Understand storage choices.

**Topics**: [15 Dynamic Programming](../dsa/15-dynamic-programming/) (1D DP)
**System design**: [Databases](../system-design/09-databases.md), [Replication & Sharding](../system-design/10-replication-and-sharding.md)

**Problems**:
- [ ] [Climbing Stairs](../dsa/15-dynamic-programming/problems/01-climbing-stairs/)
- [ ] [House Robber](../dsa/15-dynamic-programming/problems/02-house-robber/)
- [ ] [Coin Change](../dsa/15-dynamic-programming/problems/03-coin-change/)
- [ ] 3 Easy/Medium 1D DP problems from [DP practice.md](../dsa/15-dynamic-programming/practice.md)

**Daily routine**: 1 concept + 2 problems + 30 min SD. For each DP problem, write: state, transition, base case, answer location.

**Weekly review**: SD: choose a database and shard key for 4 scenarios (chat messages, orders, user profiles, metrics) and justify. Re-solve Coin Change from a blank file.

### Week 14 – Dynamic Programming II + Consistent Hashing & Queues

**Goals**: 2D DP and subsequence problems; asynchronous architecture.

**Topics**: [15 Dynamic Programming](../dsa/15-dynamic-programming/) (2D DP, subsequences)
**System design**: [Consistent Hashing](../system-design/11-consistent-hashing.md), [Message Queues & Event Streaming](../system-design/12-message-queues-and-streaming.md)

**Problems**:
- [ ] [Longest Common Subsequence](../dsa/15-dynamic-programming/problems/04-longest-common-subsequence/)
- [ ] [0/1 Knapsack](../dsa/15-dynamic-programming/problems/05-zero-one-knapsack/)
- [ ] [Longest Increasing Subsequence](../dsa/15-dynamic-programming/problems/06-longest-increasing-subsequence/)
- [ ] 3 Medium/Hard problems from [DP practice.md](../dsa/15-dynamic-programming/practice.md)

**Daily routine**: 1 concept + 2 problems + 30 min SD. Implement the consistent hashing ring from the chapter in C++ (a `std::map` + `lower_bound`).

**Weekly review**: Mock: LCS + one unseen 2D DP problem. SD: draw Kafka topics, partitions, and consumer groups from memory; explain at-least-once + idempotency.

### Week 15 – Greedy and Tries + API Design & Rate Limiting

**Goals**: Know when greedy is provably correct; use tries for prefix problems; design clean APIs.

**Topics**: [16 Greedy](../dsa/16-greedy/), [17 Tries](../dsa/17-tries/)
**System design**: [API Design](../system-design/13-api-design.md), [Rate Limiting](../system-design/14-rate-limiting.md)

**Problems**:
- [ ] [Assign Cookies](../dsa/16-greedy/problems/01-assign-cookies/)
- [ ] [Jump Game](../dsa/16-greedy/problems/02-jump-game/)
- [ ] [Non-overlapping Intervals](../dsa/16-greedy/problems/03-non-overlapping-intervals/)
- [ ] [Gas Station](../dsa/16-greedy/problems/04-gas-station/)
- [ ] [Implement Trie](../dsa/17-tries/problems/01-implement-trie/)
- [ ] [Longest Word in Dictionary](../dsa/17-tries/problems/02-longest-word-in-dictionary/)
- [ ] [Replace Words](../dsa/17-tries/problems/03-replace-words/)

**Daily routine**: 1 concept + 2 problems + 30 min SD. Implement a token bucket in C++.

**Weekly review**: SD mini-mock (30 min): design the API for a payments service with idempotency and cursor pagination. Coding mock: 1 greedy + 1 trie problem.

### Week 16 – Bit Manipulation + Microservices & Reliability

**Goals**: Finish the DSA syllabus; understand service architecture and resilience.

**Topics**: [18 Bit Manipulation](../dsa/18-bit-manipulation/)
**System design**: [Microservices & API Gateway](../system-design/15-microservices-and-api-gateway.md), [Observability & Reliability](../system-design/16-observability-and-reliability.md)

**Problems**:
- [ ] [Single Number](../dsa/18-bit-manipulation/problems/01-single-number/)
- [ ] [Number of 1 Bits](../dsa/18-bit-manipulation/problems/02-number-of-1-bits/)
- [ ] [Counting Bits](../dsa/18-bit-manipulation/problems/03-counting-bits/)
- [ ] [Power of Two](../dsa/18-bit-manipulation/problems/04-power-of-two/)
- [ ] Re-solve 6 🟡/❌ problems from Weeks 1-15

**Daily routine**: 1 concept + 2 problems + 45 min SD.

**Weekly review – Phase 3 checkpoint**: Full 45-minute coding mock (2 unseen Mediums, any topic). SD: explain circuit breaker states and retry-with-jitter to a peer.

---

## Phase 4 – Case Studies and Interview Mode (Weeks 17-20)

DSA shifts to **mixed, timed practice** and spaced re-solves. System design shifts to **full case studies** – always attempt before reading.

### Week 17 – Case Studies I: URL Shortener and Chat

**Goals**: Apply the framework end to end on two classic designs.

**System design**: [Design a URL Shortener](../system-design/17-design-url-shortener.md), [Design a Chat Application](../system-design/18-design-chat-application.md), skim [Interview Framework](../system-design/23-interview-framework.md) first

**Problems** (mixed, timed 25 min each):
- [ ] 2 array/string/hashing problems from `practice.md` files you haven't solved
- [ ] 2 two-pointer/sliding-window/binary-search problems
- [ ] 2 tree/graph problems
- [ ] Re-solve: Trapping Rain Water, Sliding Window Maximum, Merge K Sorted Lists

**Daily routine**: 2 timed problems + 45 min SD (Mon: attempt URL shortener blind, Tue: read and diff; Wed: attempt chat blind, Thu: read and diff).

**Weekly review / mock**: Mock system design interview (45 min) with a peer: URL shortener. Mock coding interview (45 min).

### Week 18 – Case Studies II: News Feed and Video Streaming

**Goals**: Handle fan-out problems and bandwidth-heavy systems.

**System design**: [Design a News Feed](../system-design/19-design-news-feed.md), [Design a Video Streaming Platform](../system-design/20-design-video-streaming-platform.md)

**Problems**:
- [ ] 2 heap/top-K problems (unseen)
- [ ] 2 DP problems (unseen)
- [ ] 2 backtracking problems (unseen)
- [ ] Re-solve: Coin Change, LIS, N-Queens, Course Schedule

**Daily routine**: 2 timed problems + 45 min SD (blind attempt → read → diff).

**Weekly review / mock**: Mock SD interview: news feed (peer plays interviewer and pushes on the celebrity problem). Mock coding interview.

### Week 19 – Case Studies III: Ride Sharing and Distributed KV Store

**Goals**: Geospatial and real-time systems; tie all building blocks together in a KV store.

**System design**: [Design a Ride Sharing Service](../system-design/21-design-ride-sharing-service.md), [Design a Distributed Key-Value Store](../system-design/22-design-distributed-key-value-store.md)

**Problems**:
- [ ] 3 Hard problems from any `practice.md` (no time limit, but follow the 25-minute attempt rule)
- [ ] 3 Medium problems, 20 minutes each
- [ ] Re-solve: Dijkstra (Network Delay Time), Word Search, Find Median from Data Stream

**Daily routine**: 2 timed problems + 45 min SD.

**Weekly review / mock**: Two mocks: one SD (ride sharing or KV store), one coding. Write down your 3 weakest areas.

### Week 20 – Interview Playbook and Final Mocks

**Goals**: Polish delivery; fix weak areas; simulate the real loop.

**System design**: [The 45-Minute System Design Interview](../system-design/23-interview-framework.md) (read in full, memorize the checklist). Practise 2 extra prompts from its list (e.g., typeahead, notification service).

**Problems**:
- [ ] Re-solve every problem still marked 🟡 or ❌
- [ ] 1 full "virtual contest" (4 problems in 90 minutes)
- [ ] Review every topic's **Checklist** section in its `README.md`

**Daily routine**: Mon-Thu: 1 coding mock (45 min) or 1 SD mock (45 min), alternating, plus 30 min targeted weak-area review. Fri: light review only.

**Final review**: Simulated onsite – 2 coding rounds + 1 SD round + 1 behavioural round in one day. Retrospective: what to keep practising after the 20 weeks.

---

## Progress Tracker

### DSA Topics

| Week | Topic | Theory read | All problems solved | practice.md done | interview.md answered | 3-day re-solve |
|---|---|---|---|---|---|---|
| 1 | [00 Foundations](../dsa/00-foundations/) | [ ] | [ ] | [ ] | [ ] | [ ] |
| 1-2 | [01 Arrays](../dsa/01-arrays/) | [ ] | [ ] | [ ] | [ ] | [ ] |
| 2 | [02 Strings](../dsa/02-strings/) | [ ] | [ ] | [ ] | [ ] | [ ] |
| 3 | [03 Hashing](../dsa/03-hashing/) | [ ] | [ ] | [ ] | [ ] | [ ] |
| 4 | [04 Two Pointers](../dsa/04-two-pointers/) | [ ] | [ ] | [ ] | [ ] | [ ] |
| 4 | [05 Sliding Window](../dsa/05-sliding-window/) | [ ] | [ ] | [ ] | [ ] | [ ] |
| 5 | [07 Binary Search](../dsa/07-binary-search/) | [ ] | [ ] | [ ] | [ ] | [ ] |
| 6 | [06 Sorting](../dsa/06-sorting/) | [ ] | [ ] | [ ] | [ ] | [ ] |
| 7 | [08 Recursion & Backtracking](../dsa/08-recursion-backtracking/) | [ ] | [ ] | [ ] | [ ] | [ ] |
| 8 | [09 Linked List](../dsa/09-linked-list/) | [ ] | [ ] | [ ] | [ ] | [ ] |
| 8 | [10 Stack & Queue](../dsa/10-stack-queue/) | [ ] | [ ] | [ ] | [ ] | [ ] |
| 9 | [11 Trees](../dsa/11-trees/) | [ ] | [ ] | [ ] | [ ] | [ ] |
| 10 | [12 Binary Search Tree](../dsa/12-binary-search-tree/) | [ ] | [ ] | [ ] | [ ] | [ ] |
| 10 | [13 Heaps](../dsa/13-heaps/) | [ ] | [ ] | [ ] | [ ] | [ ] |
| 11-12 | [14 Graphs](../dsa/14-graphs/) | [ ] | [ ] | [ ] | [ ] | [ ] |
| 13-14 | [15 Dynamic Programming](../dsa/15-dynamic-programming/) | [ ] | [ ] | [ ] | [ ] | [ ] |
| 15 | [16 Greedy](../dsa/16-greedy/) | [ ] | [ ] | [ ] | [ ] | [ ] |
| 15 | [17 Tries](../dsa/17-tries/) | [ ] | [ ] | [ ] | [ ] | [ ] |
| 16 | [18 Bit Manipulation](../dsa/18-bit-manipulation/) | [ ] | [ ] | [ ] | [ ] | [ ] |

### System Design Chapters

- [ ] Week 8 – [01 How to Approach System Design](../system-design/01-how-to-approach-system-design.md)
- [ ] Week 8 – [02 Scalability](../system-design/02-scalability.md)
- [ ] Week 9 – [03 Latency, Throughput & Estimation](../system-design/03-latency-throughput-estimation.md)
- [ ] Week 10 – [04 CAP & PACELC](../system-design/04-cap-and-pacelc.md)
- [ ] Week 10 – [05 Consistency Models](../system-design/05-consistency-models.md)
- [ ] Week 11 – [06 DNS & CDN](../system-design/06-dns-and-cdn.md)
- [ ] Week 11 – [07 Load Balancing](../system-design/07-load-balancing.md)
- [ ] Week 12 – [08 Caching](../system-design/08-caching.md)
- [ ] Week 13 – [09 Databases](../system-design/09-databases.md)
- [ ] Week 13 – [10 Replication & Sharding](../system-design/10-replication-and-sharding.md)
- [ ] Week 14 – [11 Consistent Hashing](../system-design/11-consistent-hashing.md)
- [ ] Week 14 – [12 Message Queues & Event Streaming](../system-design/12-message-queues-and-streaming.md)
- [ ] Week 15 – [13 API Design](../system-design/13-api-design.md)
- [ ] Week 15 – [14 Rate Limiting](../system-design/14-rate-limiting.md)
- [ ] Week 16 – [15 Microservices & API Gateway](../system-design/15-microservices-and-api-gateway.md)
- [ ] Week 16 – [16 Observability & Reliability](../system-design/16-observability-and-reliability.md)
- [ ] Week 17 – [17 Design a URL Shortener](../system-design/17-design-url-shortener.md)
- [ ] Week 17 – [18 Design a Chat Application](../system-design/18-design-chat-application.md)
- [ ] Week 18 – [19 Design a News Feed](../system-design/19-design-news-feed.md)
- [ ] Week 18 – [20 Design a Video Streaming Platform](../system-design/20-design-video-streaming-platform.md)
- [ ] Week 19 – [21 Design a Ride Sharing Service](../system-design/21-design-ride-sharing-service.md)
- [ ] Week 19 – [22 Design a Distributed Key-Value Store](../system-design/22-design-distributed-key-value-store.md)
- [ ] Week 20 – [23 The 45-Minute System Design Interview](../system-design/23-interview-framework.md)

### Weekly Reviews and Mocks

- [ ] Week 1 review
- [ ] Week 2 review
- [ ] Week 3 review + peer mock
- [ ] Week 4 review + timed mock
- [ ] Week 5 review + cumulative mock
- [ ] Week 6 review
- [ ] Week 7 Phase 1 checkpoint (90 min)
- [ ] Week 8 review
- [ ] Week 9 review + estimation drill
- [ ] Week 10 review + mock
- [ ] Week 11 review + mock
- [ ] Week 12 Phase 2 checkpoint (coding + SD mini-mock)
- [ ] Week 13 review
- [ ] Week 14 review + mock
- [ ] Week 15 review + SD API mini-mock
- [ ] Week 16 Phase 3 checkpoint
- [ ] Week 17 SD mock (URL shortener) + coding mock
- [ ] Week 18 SD mock (news feed) + coding mock
- [ ] Week 19 SD mock (ride sharing or KV store) + coding mock
- [ ] Week 20 simulated onsite

### Weekly Log Template

Copy this block into your notes each week:

```text
Week N
Problems solved:      __ (solved alone __ | with hints __ | needed solution __)
Re-solve list:        ...
Patterns I recognised quickly:   ...
Patterns I struggled with:       ...
SD chapters read:     ...
Mock score (1-5):     coding __  system design __
One thing to fix next week:      ...
```

## After Week 20

- Keep a maintenance cadence: 1 problem/day, 1 SD prompt/week.
- Re-solve your mistake journal problems monthly.
- Practise new SD prompts: typeahead, web crawler, notification service, ticket booking, payment system, file sync, leaderboard.
