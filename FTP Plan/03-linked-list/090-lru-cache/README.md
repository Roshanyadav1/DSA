---
title: "LRU Cache (linked list + hashmap)"
number: 90
slug: 090-lru-cache
level: Advanced
difficulty: Medium
patterns: [design, doubly-linked-list, hashmap]
link: https://leetcode.com/problems/lru-cache/
---

## Problem

Design a **Least Recently Used** cache with a fixed `capacity`:

- `get(key)`: return the value if the key exists, else `-1`. Counts as a use.
- `put(key, value)`: insert or update the key. Counts as a use. If this makes the cache exceed `capacity`, evict the **least recently used** key first.

Both operations must run in **O(1)** average time.

## Example

```text
LRUCache c(2)
put(1,1); put(2,2)
get(1)  -> 1        order (recent first): 1, 2
put(3,3)            evicts 2 -> order: 3, 1
get(2)  -> -1
put(4,4)            evicts 1 -> order: 4, 3
get(1)  -> -1
get(3)  -> 3
get(4)  -> 4
```

## Approach

**Intuition:** we need two things in O(1): find a key (hash map) and keep keys in recency order with cheap "move to front" and "remove from back" (doubly linked list). Combine them: the map stores `key -> node`, the list stores nodes from most to least recently used. Two **sentinel** nodes (`head`, `tail`) remove all null checks.

Brute force: a vector or queue of keys with timestamps, scanning to find the LRU. O(n) per operation.

Optimal:
1. **Nodes** store `key, val, prev, next`. The key is needed to erase from the map on eviction.
2. `get(key)`: if missing -> `-1`. Else unlink the node, push it to the front, return `val`.
3. `put(key, val)`:
   - Key exists: update `val`, move node to front.
   - Else, if full: remove `tail->prev` from the list and the map, `delete` it. Then create a node, push to front, add to map.
4. Helpers: `unlink(n)` and `pushFront(n)`, each 4 pointer assignments.

## Dry Run

Capacity 2 (list shown most recent first):

| Op | list | map keys | output |
|----|------|----------|--------|
| put(1,1) | 1 | {1} | |
| put(2,2) | 2 1 | {1,2} | |
| get(1) | 1 2 | {1,2} | 1 |
| put(3,3) | 3 1 | {1,3} | evict 2 |
| get(2) | 3 1 | {1,3} | -1 |
| put(4,4) | 4 3 | {3,4} | evict 1 |
| get(3) | 3 4 | {3,4} | 3 |

## Complexity

- **Time:** O(1) average per `get`/`put`: one hash lookup plus constant pointer updates.
- **Space:** O(capacity) for the map and the list nodes.

## Edge Cases

- `put` on an existing key must **not** evict anything; just update and move to front.
- Capacity 1: every new key evicts the previous one.
- `get` of a missing key must not change the order.

## Tips & Tricks

- "O(1) get and put with eviction by recency" -> **hash map + doubly linked list**.
- Sentinels make `unlink`/`pushFront` branch-free; write those two helpers first.
- Store the key inside the node; you need it to erase the evicted node from the map.
- `std::list` + `splice` is a shorter C++ alternative: `map<key, list::iterator>`, `l.splice(l.begin(), l, it)` moves in O(1).
- Free nodes in the destructor and on eviction.

## Interview Follow-ups

- LFU cache (LeetCode 460, see Stack & Queue #105): frequency buckets of LRU lists.
- Thread-safe LRU (mutex around operations, or sharded caches).
- LRU with TTL expiry per key.
- LRU with `deque + hashmap` (Stack & Queue #104) and why removal from the middle is the problem there.
