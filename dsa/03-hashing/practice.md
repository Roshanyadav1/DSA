---
title: Hashing – Practice Set
type: practice
---

## Easy

| # | Problem | Pattern | Link | Hint |
|---|---|---|---|---|
| 1 | Two Sum | Complement lookup | https://leetcode.com/problems/two-sum/ | Map value → index. |
| 2 | Contains Duplicate | Seen-set | https://leetcode.com/problems/contains-duplicate/ | `insert(...).second` is false on duplicate. |
| 3 | Majority Element | Frequency count | https://leetcode.com/problems/majority-element/ | Count, or Boyer–Moore for O(1) space. |
| 4 | Intersection of Two Arrays | Set | https://leetcode.com/problems/intersection-of-two-arrays/ | Set of first, probe with second. |
| 5 | Happy Number | Seen-set (cycle) | https://leetcode.com/problems/happy-number/ | Stop when a sum repeats. |
| 6 | Contains Duplicate II | Map value → last index | https://leetcode.com/problems/contains-duplicate-ii/ | Check `i − last[x] ≤ k`. |
| 7 | Word Pattern | Two-way mapping | https://leetcode.com/problems/word-pattern/ | Map char→word and word→char. |

## Medium

| # | Problem | Pattern | Link | Hint |
|---|---|---|---|---|
| 1 | Group Anagrams | Canonical key | https://leetcode.com/problems/group-anagrams/ | Sorted string as key. |
| 2 | Longest Consecutive Sequence | Set + sequence start | https://leetcode.com/problems/longest-consecutive-sequence/ | Start only when `x−1` missing. |
| 3 | Subarray Sum Equals K | Prefix sum + map | https://leetcode.com/problems/subarray-sum-equals-k/ | Seed map with `{0:1}`. |
| 4 | Top K Frequent Elements | Count + bucket sort | https://leetcode.com/problems/top-k-frequent-elements/ | Buckets indexed by frequency. |
| 5 | 4Sum II | Pair sums in map | https://leetcode.com/problems/4sum-ii/ | Store all A+B, look up −(C+D). |
| 6 | Continuous Subarray Sum | Prefix mod + map | https://leetcode.com/problems/continuous-subarray-sum/ | Same remainder twice ⇒ multiple of k. |
| 7 | Longest Subarray with Sum K (GFG) | Prefix sum + first index | https://www.geeksforgeeks.org/problems/longest-sub-array-with-sum-k0809/1 | Store first occurrence only. |

## Hard

| # | Problem | Pattern | Link | Hint |
|---|---|---|---|---|
| 1 | First Missing Positive | Index as hash | https://leetcode.com/problems/first-missing-positive/ | Place `x` at `x−1`. |
| 2 | Substring with Concatenation of All Words | Map of word counts + window | https://leetcode.com/problems/substring-with-concatenation-of-all-words/ | Slide by word length. |
| 3 | Count of Subarrays with XOR K (GFG) | Prefix xor + map | https://www.geeksforgeeks.org/problems/count-subarray-with-given-xor/1 | `pre ^ k` instead of `pre − k`. |
| 4 | Max Points on a Line | Slope hashing | https://leetcode.com/problems/max-points-on-a-line/ | Normalise slope with gcd. |
| 5 | LRU Cache | Hash map + linked list | https://leetcode.com/problems/lru-cache/ | Map key → list iterator. |

## Revision Plan

- **Day 1:** Solve all Easy problems; write seen-map, frequency count and prefix-sum+map templates from memory.
- **Day 3:** Redo Group Anagrams, Longest Consecutive, Subarray Sum Equals K without notes; trace with negative numbers.
- **Day 7:** Top K Frequent, 4Sum II, Continuous Subarray Sum. Explain why sliding window fails with negatives.
- **Day 21:** Timed (60 min): LRU Cache + one Medium. Review hashing internals (load factor, rehash, worst case).
