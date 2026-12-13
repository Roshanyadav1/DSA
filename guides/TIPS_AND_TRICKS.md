---
title: Tips & Tricks to Solve Any Problem
---

# Tips & Tricks to Solve Any Problem

Each topic also has its own `tips.md` (for example [Arrays tips](../dsa/01-arrays/tips.md)). This page covers the habits that apply to every problem.

## 1. A 6-Step Method for Every Problem

| Step | What you do | Time |
|---|---|---|
| **1. Understand** | Restate the problem in your own words. Ask about input size, duplicates, negatives, empty input, and what to return. | 2–3 min |
| **2. Examples** | Work through the given example by hand, then invent one edge case (empty, single element, all equal). | 2–3 min |
| **3. Brute force** | Say the simplest correct idea and its complexity, even if it's slow. | 2 min |
| **4. Optimize** | Find the repeated work and remove it (see the tables below). | 5–10 min |
| **5. Code** | Write clean code with meaningful names. Use helper functions. | 10–15 min |
| **6. Test** | Dry-run your code on the example and on edge cases. Fix bugs before running it. | 3–5 min |

> 💡 If you've been stuck for **25 minutes**, read a hint, not the full solution. After you read a solution, close it and write the code yourself from memory. Re-solve it after 3 days.

## 2. Constraints Tell You the Target Complexity

A computer does about 10⁸ simple operations per second. Work backwards from `n`:

| n up to | Target complexity | Typical techniques |
|---|---|---|
| ≤ 10–12 | O(n!) | permutations, brute-force backtracking |
| ≤ 20–25 | O(2ⁿ) | subsets, bitmask DP |
| ≤ 100 | O(n³) | 3 nested loops, Floyd–Warshall, interval DP |
| ≤ 1,000–5,000 | O(n²) | 2D DP, all pairs |
| ≤ 10⁵–10⁶ | O(n log n) or O(n) | sorting, heap, binary search, two pointers, hashing, sliding window |
| ≤ 10⁹ or more | O(log n) or O(1) | binary search on the answer, math |

## 3. Keywords That Point to a Pattern

| If the problem says… | Think of… |
|---|---|
| "sorted array", "find in O(log n)" | **Binary search** (also: binary search on the answer) |
| "pair / triplet with sum", "sorted", "in-place" | **Two pointers** |
| "contiguous subarray / substring", "longest / shortest with condition" | **Sliding window** |
| "subarray sum equals K", "range sum" | **Prefix sum + hash map** |
| "seen before?", "count frequency", "O(1) lookup" | **Hash map / set** |
| "next greater / smaller", "previous greater" | **Monotonic stack** |
| "top K", "K-th largest", "median of a stream" | **Heap** |
| "all combinations / permutations / subsets" | **Backtracking** |
| "minimum steps", "shortest path in an unweighted grid" | **BFS** |
| "connected components", "islands", "is there a path" | **DFS / BFS / Union-Find** |
| "dependencies", "ordering", "prerequisites" | **Topological sort** |
| "shortest path with weights" | **Dijkstra** |
| "count the ways", "min/max cost", "can you reach" plus choices | **Dynamic programming** |
| "intervals", "meetings", "schedule" | **Sort by start/end, then greedy** |
| "prefix", "dictionary of words", "autocomplete" | **Trie** |
| "appears once while others appear twice", "power of two" | **Bit manipulation (XOR, `n & (n-1)`)** |
| "linked list cycle", "middle of list" | **Fast & slow pointers** |

## 4. How to Optimize: Remove the Repeated Work

1. **Nested loop searching for something?** → Store what you've seen in a **hash map**.
2. **Recomputing range sums?** → **Prefix sums**.
3. **Recomputing a window from scratch?** → **Slide** it: add the element entering, remove the one leaving.
4. **Recursion solving the same sub-problem again?** → **Memoize** (DP).
5. **Need the min/max repeatedly?** → **Heap** or **monotonic deque**.
6. **Array is sorted, or could be?** → **Binary search** or **two pointers**. Sorting first costs O(n log n) and often pays for itself.
7. **Searching for the answer value itself?** If "is X enough?" is monotonic, **binary search on X**.

## 5. When You're Stuck

- [ ] Did I solve a small example **by hand** and notice how I did it?
- [ ] Can I solve a **simpler version**: smaller n, no duplicates, or sorted input?
- [ ] What if I **sort** the input first?
- [ ] What if I process it **from the end** or **from both ends**?
- [ ] What **extra information** could I store as I go (a count, max so far, last index, a map)?
- [ ] Can I describe the answer with a **recurrence**, i.e. the answer for i in terms of i−1?
- [ ] Is there a related problem I already know (see the topic's *Related Problems*)?

## 6. Edge-Case Checklist

`empty input` · `one element` · `all elements equal` · `already sorted / reverse sorted` · `negative numbers and zeros` · `duplicates` · `very large values (overflow!)` · `k = 0, k > n` · `disconnected graph` · `cycle` · `null / single-node tree or list`

## 7. C++ Tricks That Save Time

```cpp
ios::sync_with_stdio(false); cin.tie(nullptr);   // fast I/O
long long sum = 0;                                // avoid int overflow (int max ≈ 2.1e9)
int mid = lo + (hi - lo) / 2;                     // overflow-safe midpoint
sort(v.begin(), v.end(), [](auto& a, auto& b){ return a[1] < b[1]; }); // custom sort
for (auto& [key, val] : mp) { ... }               // structured bindings (C++17)
priority_queue<int, vector<int>, greater<int>> minHeap;
auto it = lower_bound(v.begin(), v.end(), x);     // first element >= x
accumulate(v.begin(), v.end(), 0LL);              // 0LL makes the sum long long
iota(parent.begin(), parent.end(), 0);            // 0,1,2,... (Union-Find init)
__builtin_popcount(x);                            // count set bits
v.reserve(n);                                     // avoid repeated reallocations
int dr[] = {1,-1,0,0}, dc[] = {0,0,1,-1};         // 4-direction grid moves
```

**Common bugs:** `v.size() - 1` when `v` is empty (`size()` is unsigned, so this wraps to a huge number). Using `mp[key]` to check membership (it *inserts* the key; use `count` / `find`). Modifying a container while iterating over it. Forgetting `visited` in BFS/DFS. Off-by-one in `while (lo <= hi)` vs `<`.

## 8. Debugging Tricks

- Print the state **inside** the loop: `cerr << i << ' ' << sum << '\n';` (`cerr` doesn't mix with the answer output).
- Shrink the failing input to the **smallest** case that still fails.
- Write a **brute-force** version and compare its output with your optimized version on random small inputs.
- Re-read the problem: many "bugs" are misunderstood requirements.

## 9. Talking Through It in an Interview

1. Repeat the problem back and **ask clarifying questions**.
2. Explain the **brute force** and its complexity *before* coding.
3. Say which pattern you think fits and **why** ("it asks for the longest contiguous substring, so I'm thinking sliding window").
4. Get agreement on the approach, **then** code. Talk while you type.
5. **Test** your code out loud with an example, then state the final time and space complexity.
6. If you get stuck, say what you're thinking. Interviewers give hints to people who think out loud.
