---
title: Hashing
slug: hashing
order: 3
week: "Week 3"
summary: Hash maps and sets give O(1) average lookups — the single most useful tool for turning O(n²) brute force into O(n).
---

## What & Why

A **hash table** stores key → value pairs and finds any key in **O(1) on average**. It does this
by running the key through a **hash function** that turns it into an array index ("bucket").

**Analogy:** a cloakroom. You hand over your coat and get ticket #42; to retrieve it the attendant
goes straight to hook 42 instead of searching every hook. The hash function is the ticket machine.

Why it matters in interviews: a huge class of problems has a brute force of "for each element,
search all other elements" (O(n²)). If you instead **remember what you've seen** in a hash map,
each search becomes O(1) → the whole solution becomes O(n). Two Sum is the poster child.

## Core Concepts

### How a hash table works

```
 key "apple" --hash()--> 9832471 --% 8--> bucket 7

 buckets (array of lists)  — "separate chaining"
  0: []
  1: ["kiwi"->3]
  2: []
  3: ["fig"->1] -> ["plum"->4]     <- collision: two keys in one bucket
  4: []
  5: []
  6: []
  7: ["apple"->5]
```

- **Collision:** two keys map to the same bucket. `std::unordered_map` chains them in a list.
- **Load factor** = size / bucket_count. When it exceeds 1.0 the table **rehashes** (doubles
  buckets and reinserts everything) — O(n) occasionally, amortised O(1).
- **Worst case:** if all keys collide, every operation degrades to O(n). Adversarial test data can
  do this to `unordered_map<int,...>`; a custom random hash fixes it.

### C++ hash containers

| Container | Stores | Duplicates | Ordered | Typical use |
|---|---|---|---|---|
| `unordered_set<T>` | keys | no | no | "have I seen x?" |
| `unordered_map<K,V>` | key → value | unique keys | no | counts, index lookup |
| `unordered_multiset<T>` | keys | yes | no | rare |
| `set` / `map` | (tree) | no | **yes** | need order / floor / ceil |
| `int cnt[26]` / `vector<int>` | small int keys | — | yes | **fastest** when keys are small |

### Keys must be hashable

`int`, `long long`, `char`, `string` work out of the box. `pair<int,int>` and `vector<int>` do
**not** — either encode them (`to_string(a) + "#" + to_string(b)`, or `1LL * a * BIG + b`), use
`map` (which only needs `<`), or provide a custom hash.

## Operations & Complexity

| Operation | Time (avg) | Time (worst) | Space | Notes |
|---|---|---|---|---|
| insert / `m[k] = v` | O(1) | O(n) | O(1) | may trigger rehash |
| lookup `count(k)` / `find(k)` | O(1) | O(n) | O(1) | `count` returns 0/1 |
| erase | O(1) | O(n) | O(1) | |
| iterate all | O(n + buckets) | — | O(1) | order is unspecified |
| build from n items | O(n) | O(n²) | O(n) | `reserve(n)` avoids rehashes |
| `map` / `set` ops | O(log n) | O(log n) | O(1) | balanced BST |

## Patterns & Templates

### Pattern 1: Seen-Set / Complement Lookup

**When to use:** "find a pair with property P", "does x exist", Two Sum, contains duplicate.

```cpp
unordered_map<int,int> seen;                // value -> index
for (int i = 0; i < n; i++) {
    int need = target - a[i];
    if (seen.count(need)) return {seen[need], i};
    seen[a[i]] = i;                         // insert AFTER checking (don't pair with itself)
}
```

**Worked example:** `a = [2, 7, 11, 15]`, `target = 9`: i=0 need 7 (absent), store 2; i=1 need 2
(present at 0) → `[0, 1]`.

### Pattern 2: Frequency Counting

**When to use:** majority element, top-k frequent, anagrams, "first unique".

```cpp
unordered_map<int,int> freq;
for (int x : a) freq[x]++;                  // operator[] default-constructs 0
for (auto& [val, cnt] : freq) { /* ... */ }
```

**Worked example:** `[1,1,1,2,2,3]` → `{1:3, 2:2, 3:1}`.

### Pattern 3: Grouping by a Canonical Key

**When to use:** group anagrams, group shifted strings, group by any invariant.

```cpp
unordered_map<string, vector<string>> groups;
for (auto& s : strs) {
    string key = s; sort(key.begin(), key.end());   // all anagrams share this key
    groups[key].push_back(s);
}
```

**Worked example:** `"eat","tea","ate"` all have key `"aet"` → same group.

### Pattern 4: Prefix Sum + Hash Map

**When to use:** count/find subarrays whose sum (or xor, or balance) equals K — works with
negative numbers where sliding window fails.

```cpp
unordered_map<long long,int> cnt{{0, 1}};   // empty prefix has sum 0
long long pre = 0; int ans = 0;
for (int x : a) {
    pre += x;
    if (cnt.count(pre - k)) ans += cnt[pre - k]; // earlier prefixes that leave sum k
    cnt[pre]++;
}
```

**Worked example:** `a = [1, 2, 3]`, `k = 3`: prefixes 1, 3, 6 → at 3 find `0` (1 time),
at 6 find `3` (1 time) → 2 subarrays (`[1,2]`, `[3]`).

### Pattern 5: Set for O(1) Membership + "Start of Sequence" Check

**When to use:** longest consecutive sequence, finding missing items without sorting.

```cpp
unordered_set<int> st(a.begin(), a.end());
for (int x : st)
    if (!st.count(x - 1)) { /* x starts a run; walk x+1, x+2, ... */ }
```

## Common Pitfalls

- **`m[key]` inserts a default value** — checking `if (m[key])` silently grows the map. Use
  `count`/`find` for existence checks.
- **Inserting before checking** in Two Sum lets an element pair with itself.
- **Unhashable keys** (`pair`, `vector`) in `unordered_map` → compile error; encode or use `map`.
- **Assuming iteration order** — `unordered_map` order is arbitrary and can change after rehash.
- **Worst-case O(n)** — mention anti-hash tests; `reserve` + custom hash or `map` when it matters.
- **Overflow in prefix sums** used as keys → use `long long`.
- **Forgetting the `{0, 1}` seed** in prefix-sum counting misses subarrays starting at index 0.

## Problems in this Topic

- [01 – Two Sum](./problems/01-two-sum/) — store value → index; look up `target − x`.
- [02 – Contains Duplicate](./problems/02-contains-duplicate/) — insert into a set; a failed insert means duplicate.
- [03 – Group Anagrams](./problems/03-group-anagrams/) — sorted string (or 26-count) as the key.
- [04 – Longest Consecutive Sequence](./problems/04-longest-consecutive-sequence/) — only start counting at `x` when `x − 1` is absent.
- [05 – Subarray Sum Equals K](./problems/05-subarray-sum-equals-k/) — prefix sums + count of earlier prefixes equal to `pre − k`.

## Checklist

- [ ] I can explain hashing, collisions, load factor and rehashing.
- [ ] I know when `unordered_map` is O(n) and how to defend against it.
- [ ] I can choose between `unordered_map`, `map`, and a plain count array.
- [ ] I can convert an O(n²) pair search into O(n) with a seen-map.
- [ ] I can group items by a canonical key.
- [ ] I can count subarrays with sum K using prefix sums + hash map (including negatives).
- [ ] I avoid accidental insertions with `operator[]`.
