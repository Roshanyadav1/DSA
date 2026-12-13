---
title: "Implement HashMap"
number: 226
slug: 226-implement-hashmap
level: Hashing & Trie
difficulty: Easy
patterns: [hashing, design, separate-chaining]
link: https://leetcode.com/problems/design-hashmap/
---

## Problem

Design a `MyHashMap` **without** using any built-in hash table (`unordered_map`, `map`, …). It stores integer keys and values and supports:

- `put(key, value)`: insert the pair, or overwrite the value if `key` already exists.
- `get(key)`: return the value mapped to `key`, or `-1` if the key is absent.
- `remove(key)`: delete `key` and its value if present.

Keys and values are in `[0, 10^6]`, with up to `10^4` calls.

## Example

```text
Input:
  ["MyHashMap","put","put","get","get","put","get","remove","get"]
  [[],         [1,1],[2,2],[1],  [3],  [2,1],[2],  [2],     [2]]
Output:
  [null,       null, null, 1,    -1,   null, 1,    null,    -1]
Explanation:
  put(1,1), put(2,2) -> get(1)=1, get(3)=-1 (absent)
  put(2,1) overwrites -> get(2)=1
  remove(2)           -> get(2)=-1
```

## Approach

**Intuition:** A hash map is just an array of *buckets*. A hash function turns a key into a bucket index in O(1). Different keys may land in the same bucket (a *collision*), so each bucket holds a small list of `(key, value)` pairs. This is **separate chaining**. With a decent table size and a good spread, each bucket stays short, so every operation is O(1) on average.

Brute force: a plain array of size `10^6 + 1` indexed by key. It is O(1) per operation but wastes O(10^6) memory and does not work for large or negative keys.

**Separate chaining:**

1. Pick a prime number of buckets, e.g. `M = 10007`, and use `hash(key) = key % M`.
2. `put`: walk the bucket's list. If the key exists, overwrite its value. Otherwise append `(key, value)`.
3. `get`: walk the bucket's list and return the value if the key is found, else `-1`.
4. `remove`: walk the bucket's list and erase the node with that key.
5. (Production version) Track `size`. When `size / M` (the *load factor*) exceeds about 0.75, double the bucket count and rehash every pair.

## Dry Run

`M = 10007`, so small keys map to themselves.

| Operation | Bucket | Bucket contents after | Returns |
|-----------|--------|-----------------------|---------|
| put(1,1)  | 1      | [(1,1)]               | –       |
| put(2,2)  | 2      | [(2,2)]               | –       |
| get(1)    | 1      | [(1,1)]               | 1       |
| get(3)    | 3      | []                    | -1      |
| put(2,1)  | 2      | [(2,1)] (overwritten) | –       |
| get(2)    | 2      | [(2,1)]               | 1       |
| remove(2) | 2      | []                    | –       |
| get(2)    | 2      | []                    | -1      |

## Complexity

- **Time:** O(1) average per operation, because a good hash keeps buckets at O(n/M) length. The worst case is O(n) if every key collides into one bucket.
- **Space:** O(M + n), for the bucket array plus one node per stored pair.

## Edge Cases

- `put` on an existing key must **overwrite** the value, not add a duplicate node.
- `remove` on a missing key does nothing.
- `get` on an empty map returns `-1`.
- Keys that collide (e.g. `5` and `5 + M`) must both be stored and found correctly.
- Negative keys: use `((key % M) + M) % M` so the index is never negative.

## Tips & Tricks

- "Design X without built-in library" means arrays plus linked lists, and possibly a hash function you write yourself.
- Use a **prime** bucket count so keys with a common pattern (all even, multiples of 10) still spread out.
- Remember the three pieces: **hash function, collision strategy, resize policy**.
- Common mistake: forgetting the overwrite check in `put`. You then end up with duplicate keys and stale values.
- Open addressing (linear probing) is the other collision strategy. With it, `remove` needs a *tombstone* marker so later lookups do not stop early.

## Interview Follow-ups

- Implement it with **open addressing** (linear or quadratic probing) and explain tombstones.
- Add **dynamic resizing** with a load factor and analyse the amortised cost.
- Make it generic (`template<K, V>`) with a user-supplied hash.
- How would you make it thread-safe? (Lock per bucket, i.e. lock striping.)
