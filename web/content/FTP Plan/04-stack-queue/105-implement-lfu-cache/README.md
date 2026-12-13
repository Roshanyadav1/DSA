---
title: "Implement LFU Cache"
number: 105
slug: 105-implement-lfu-cache
level: Advanced
difficulty: Hard
patterns: [design, hashing, linked-list]
link: https://leetcode.com/problems/lfu-cache/
---

## Problem

Design a **Least Frequently Used** cache with a fixed `capacity`:

- `get(key)`: return the value if present, else `-1`. A successful get increments the key's use count.
- `put(key, value)`: insert or update (an update also counts as a use). When full, evict the key
  with the **lowest use count**. Break ties by evicting the **least recently used** among them.

Both operations must be O(1) on average.

## Example

```text
LFUCache(2)
put(1,1), put(2,2)
get(1)   -> 1        freq: 1→2, 2→1
put(3,3)             evicts 2 (lowest freq)
get(2)   -> -1
get(3)   -> 3        freq: 1→2, 3→2
put(4,4)             tie at freq 2 → evict LRU = key 1
get(1)   -> -1
get(3)   -> 3
get(4)   -> 4
```

## Approach

LRU (#104) needed a single recency list. LFU needs **one recency list per frequency**, plus a
pointer to the smallest frequency that is currently present (`minFreq`).

- `keys`: `key → {value, freq, iterator into buckets[freq]}`
- `buckets`: `freq → list of keys` (front = most recent)
- `minFreq`: the bucket to evict from

The insight that keeps it O(1) is that `minFreq` only changes in two predictable ways. A new key
resets it to 1. Bumping the last key out of the `minFreq` bucket makes it `minFreq + 1`.

Brute force: scan all keys for min (freq, lastUsed) on eviction. That is O(n). A heap gives O(log n).

1. `bump(key)`: remove it from `buckets[f]`. If that bucket is now empty and `f == minFreq`, do `minFreq++`.
   Then push it to the front of `buckets[f+1]`.
2. `get`: if missing return `-1`, else `bump` and return the value.
3. `put` existing: update the value and `bump`.
4. `put` new: if full, evict `buckets[minFreq].back()`. Insert with freq 1 and set `minFreq = 1`.

## Dry Run

| op | buckets (freq: keys, front = recent) | minFreq | result |
|---|---|---|---|
| put(1,1) | 1:[1] | 1 | |
| put(2,2) | 1:[2,1] | 1 | |
| get(1) | 1:[2], 2:[1] | 1 | 1 |
| put(3,3) | evict 2 → 1:[3], 2:[1] | 1 | |
| get(3) | 2:[3,1] | 2 | 3 |
| put(4,4) | evict back of 2 = key 1 → 1:[4], 2:[3] | 1 | |
| get(4) | 2:[4,3] | 2 | 4 |

## Complexity

- **Time:** O(1) average per operation. Hashmap lookups plus list insert/erase by iterator.
- **Space:** O(capacity) across the maps and lists.

## Edge Cases

- Capacity 0: `put` must do nothing (otherwise you would evict from an empty bucket).
- Frequency ties: evict the LRU among the min-frequency keys (the list **back**).
- An update via `put` counts as a use, so it increments the frequency.
- Remove empty buckets so `minFreq` logic stays correct.

## Tips & Tricks

- Think of it as "LRU per frequency + minFreq pointer".
- `minFreq = 1` after inserting any new key. That is why no search is ever needed.
- Store the list iterator in the key map, because without it removal is O(n).
- Common bugs: evicting *after* inserting (the new key could get evicted), and not handling capacity 0.

## Interview Follow-ups

- Compare LRU vs LFU in practice (LFU suffers from "cache pollution" by old popular keys, so frequencies are aged).
- Implement with a single ordered set of `(freq, time, key)`, giving O(log n), which is simpler to code.
- Support `delete(key)` and TTL expiry.
- Design a distributed cache with an LFU policy.
