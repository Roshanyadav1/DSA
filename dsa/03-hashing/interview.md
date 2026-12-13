---
title: Hashing – Interview Questions
type: interview
---

## Conceptual Questions

### Q1. How does a hash map achieve O(1) average lookup?

A hash function converts the key to an integer, which is reduced modulo the number of buckets to
an array index. Array indexing is O(1), and with a good hash and a bounded load factor each bucket
holds O(1) items on average, so a lookup inspects only a constant number of entries.

### Q2. What is a collision and how is it handled?

Two different keys landing in the same bucket. **Separate chaining** (used by `std::unordered_map`)
stores a linked list per bucket. **Open addressing** (linear/quadratic probing, Robin Hood) stores
everything in the array and probes for the next free slot.

### Q3. What is the load factor and what happens when it grows?

Load factor = elements / buckets. When it exceeds `max_load_factor()` (1.0 by default in C++), the
table rehashes: allocates more buckets (~2×) and reinserts every element. That single insert is
O(n), but amortised over all inserts it's O(1). `reserve(n)` pre-sizes to avoid rehashing.

### Q4. When is a hash map operation O(n)?

When many keys collide into one bucket — bad hash function or adversarial input. Competitive
programmers attack `unordered_map<int>` with crafted keys; defences: a randomised custom hash
(e.g. splitmix64 with a time-based seed) or falling back to `std::map` (guaranteed O(log n)).

### Q5. `unordered_map` vs `map`?

`unordered_map`: hash table, O(1) average, unordered, needs `std::hash<K>`. `map`: red-black tree,
O(log n) guaranteed, keys sorted, supports `lower_bound`/`upper_bound`, needs only `operator<`.
Pick `map` when you need ordering, range queries, or worst-case guarantees.

### Q6. Why can't I use `pair<int,int>` as an `unordered_map` key directly?

The standard library provides no `std::hash<pair<...>>`. Options: use `map<pair<int,int>,V>`,
encode as `long long` (`(long long)a << 32 | (unsigned)b`), encode as string, or write a custom
hash struct and pass it as the third template argument.

### Q7. What does `m[key]` do if the key is missing?

It inserts `key` with a value-initialised value (0 for `int`) and returns a reference to it. That's
convenient for counting (`m[x]++`) but a bug when you only meant to check existence — use
`m.count(key)` or `m.find(key) != m.end()`.

### Q8. How does hashing turn Two Sum from O(n²) to O(n)?

Instead of searching all later elements for `target − x` (O(n) each), we keep a map of values seen
so far; checking whether the complement was seen is O(1). One pass → O(n) time, O(n) space —
a classic time/space trade-off.

### Q9. Why use prefix sums with a hash map instead of a sliding window for "subarray sum = k"?

Sliding window relies on the sum increasing when the window grows, which only holds for
non-negative numbers. With negatives, the window can't decide when to shrink. Prefix sums handle
any values: sum(i+1..j) = pre[j] − pre[i] = k ⇔ pre[i] = pre[j] − k, which is a hash lookup.

### Q10. What makes a good hash function?

Deterministic, fast, spreads keys uniformly across buckets, and small input changes produce
very different outputs (avalanche). For strings, polynomial rolling hashes are standard.

### Q11. Hash set vs a boolean/count array?

If keys are small, dense integers (letters, values ≤ 10⁶), a plain array is faster (no hashing, cache
friendly) and has no worst-case blow-up. Use hash containers for large or sparse key spaces.

## Coding Questions Asked Frequently

| Problem | Companies | Key idea |
|---|---|---|
| Two Sum | Amazon, Google, Meta, Apple | Map value → index |
| Group Anagrams | Amazon, Meta, Uber, Bloomberg | Sorted string key |
| Longest Consecutive Sequence | Google, Amazon, Meta | Set; start only at run beginnings |
| Subarray Sum Equals K | Meta, Amazon, Google | Prefix sum counts |
| Top K Frequent Elements | Amazon, Meta, Apple | Count + bucket sort / heap |
| LRU Cache | Amazon, Microsoft, Meta, Google | Hash map + doubly linked list |
| Contains Duplicate | Amazon, Apple, Adobe | Set insert check |
| Valid Sudoku | Amazon, Apple, Uber | Sets per row/col/box |

## How to Talk Through It

- When you see a brute force with an inner "search" loop, say: **"I can trade space for time by remembering what I've seen in a hash map."**
- State what the **key** and **value** are explicitly ("key = value seen, value = its index").
- Mention average **O(1)** but acknowledge worst-case **O(n)** — interviewers appreciate the nuance.
- Discuss space: O(n) extra memory; ask if that's acceptable or if a sort-based O(1)-space approach is preferred.
- For counting problems, mention the `{0: 1}` seed and why it's needed.
