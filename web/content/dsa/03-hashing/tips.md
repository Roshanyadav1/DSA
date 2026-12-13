---
title: Hashing – Tips & Tricks
type: tips
---

## Tips & Tricks

1. **"Have I seen X?" → set. "Where/how many?" → map.** This one question solves half of all easy/medium problems.
2. **Complement lookup.** Two Sum: before inserting `x`, check whether `target - x` is already in the map. One pass, O(n).
3. **Prefix sum + hashmap.** Count of subarrays with sum k: count how many earlier prefixes equal `prefix - k`. Seed it with `mp[0] = 1`!
4. **Group by a canonical key.** For group anagrams, the key is the sorted word (or a 26-count signature).
5. **Sequence starts.** Longest consecutive sequence: only start counting at `x` when `x - 1` is **not** in the set. That keeps it O(n).
6. **Pitfall.** `mp[key]` inserts a default value. Use `mp.count(key)` or `mp.find(key)` to test membership.
7. **Speed-up.** Call `mp.reserve(n)` to avoid rehashing. Use `map` (sorted) only when you need ordered keys.

> 💡 See also: [General problem-solving tips](../../guides/TIPS_AND_TRICKS.md)
