---
title: "LRU Cache with deque + hashmap"
number: 104
slug: 104-lru-cache-with-deque-hashmap
level: Intermediate
difficulty: Medium
patterns: [design, hashing, linked-list]
link: https://leetcode.com/problems/lru-cache/
---

## Problem

Design a **Least Recently Used** cache with a fixed `capacity`:

- `get(key)`: return the value if present (and mark it as recently used), else `-1`.
- `put(key, value)`: insert or update. If this exceeds capacity, evict the least recently used key first.

Both operations must be O(1) on average.

## Example

```text
LRUCache(2)
put(1,1), put(2,2)
get(1)   -> 1        (order, most recent first: 1, 2)
put(3,3)             (evicts 2)
get(2)   -> -1
put(4,4)             (evicts 1)
get(1)   -> -1
get(3)   -> 3
get(4)   -> 4
```

## Approach

We need two things in O(1). We need **lookup by key**, which a hashmap gives. We also need
**reordering by recency** with removal from the middle, which a doubly linked list gives. The
list is the "deque": most recent at the front, LRU at the back. The hashmap stores
`key → (value, iterator to its list node)`, so we can jump straight to the node and move it.

Brute force: a vector of keys in recency order. Moving or removing costs O(n).

1. `get(key)`: if missing, return `-1`. Otherwise move its node to the front (`list::splice`) and return the value.
2. `put(key, value)`:
   - key exists → update the value, move it to the front.
   - else if full → remove `list.back()` from both the list and the map.
   - push the key to the front and store the iterator in the map.

## Dry Run

| op | list (front = MRU) | map keys | returns |
|---|---|---|---|
| put(1,1) | [1] | {1} | |
| put(2,2) | [2, 1] | {1,2} | |
| get(1) | [1, 2] | {1,2} | 1 |
| put(3,3) | evict 2 → [3, 1] | {1,3} | |
| get(2) | [3, 1] | {1,3} | -1 |
| put(4,4) | evict 1 → [4, 3] | {3,4} | |
| get(3) | [3, 4] | {3,4} | 3 |

## Complexity

- **Time:** O(1) average for get and put. Hashmap lookup plus list splice, push and pop are all O(1).
- **Space:** O(capacity) for the list and the map.

## Edge Cases

- `put` on an existing key must **not** evict anything. It only updates and refreshes.
- Capacity 1: every new key evicts the previous one.
- `get` on a missing key must not change the order.
- Evict before inserting, and erase the evicted key from the map too.

## Tips & Tricks

- "O(1) lookup **and** O(1) reorder/evict" means hashmap + doubly linked list. Remember it as "map finds, list orders".
- In C++, `list::splice` moves a node without invalidating iterators, so it is perfect here.
- Why not `std::deque`? Erasing from its middle is O(n) and invalidates iterators. A linked list is the right "deque".
- Common bugs: forgetting to update the map on eviction, and treating an update of an existing key as a new insert.

## Interview Follow-ups

- LFU cache (#105): evict the least *frequently* used key.
- Add a TTL (expiry time) per key.
- Make it thread-safe, or sharded for high concurrency.
- Implement the doubly linked list by hand with dummy head/tail nodes (often asked).
