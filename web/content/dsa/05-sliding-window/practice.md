---
title: Sliding Window – Practice Set
type: practice
---

## Easy

| # | Problem | Pattern | Link | Hint |
|---|---|---|---|---|
| 1 | Maximum Average Subarray I | Fixed window | https://leetcode.com/problems/maximum-average-subarray-i/ | Keep a running sum of k elements; divide only at the end. |
| 2 | Contains Duplicate II | Fixed window + set | https://leetcode.com/problems/contains-duplicate-ii/ | Keep a set of the last k elements; erase the one that leaves. |
| 3 | Defuse the Bomb | Fixed window (circular) | https://leetcode.com/problems/defuse-the-bomb/ | Use index `% n` to wrap around. |
| 4 | Minimum Recolors to Get K Consecutive Black Blocks | Fixed window count | https://leetcode.com/problems/minimum-recolors-to-get-k-consecutive-black-blocks/ | Count 'W' in each window of size k; take the minimum. |
| 5 | Max Sum Subarray of size K (GFG) | Fixed window | https://www.geeksforgeeks.org/problems/max-sum-subarray-of-size-k5313/1 | Add right, subtract `a[right-k]`. |
| 6 | Substrings of Size Three with Distinct Characters | Fixed window | https://leetcode.com/problems/substrings-of-size-three-with-distinct-characters/ | Check the 3 characters at every position. |

## Medium

| # | Problem | Pattern | Link | Hint |
|---|---|---|---|---|
| 1 | Longest Substring Without Repeating Characters | Variable (longest) | https://leetcode.com/problems/longest-substring-without-repeating-characters/ | Shrink while the new char's count > 1. |
| 2 | Minimum Size Subarray Sum | Variable (shortest) | https://leetcode.com/problems/minimum-size-subarray-sum/ | Shrink while sum ≥ target, recording length. |
| 3 | Permutation in String | Fixed + frequency | https://leetcode.com/problems/permutation-in-string/ | Compare 26-length count arrays. |
| 4 | Find All Anagrams in a String | Fixed + frequency | https://leetcode.com/problems/find-all-anagrams-in-a-string/ | Same as above, collect every start index. |
| 5 | Longest Repeating Character Replacement | Variable + max freq | https://leetcode.com/problems/longest-repeating-character-replacement/ | Window valid if `len - maxFreq ≤ k`. |
| 6 | Max Consecutive Ones III | Variable (at most k zeros) | https://leetcode.com/problems/max-consecutive-ones-iii/ | Count zeros in window; shrink when > k. |
| 7 | Fruit Into Baskets | At most 2 distinct | https://leetcode.com/problems/fruit-into-baskets/ | Map of counts; shrink while `map.size() > 2`. |
| 8 | Subarray Product Less Than K | Variable, count windows | https://leetcode.com/problems/subarray-product-less-than-k/ | Each valid `right` adds `right-left+1` subarrays. |

## Hard

| # | Problem | Pattern | Link | Hint |
|---|---|---|---|---|
| 1 | Sliding Window Maximum | Monotonic deque | https://leetcode.com/problems/sliding-window-maximum/ | Deque of indices with decreasing values. |
| 2 | Minimum Window Substring | Variable (shortest) + need count | https://leetcode.com/problems/minimum-window-substring/ | Track how many required chars are satisfied. |
| 3 | Subarrays with K Different Integers | atMost(k) − atMost(k−1) | https://leetcode.com/problems/subarrays-with-k-different-integers/ | "Exactly k" = difference of two "at most" counts. |
| 4 | Sliding Window Median | Two heaps / multiset | https://leetcode.com/problems/sliding-window-median/ | Use a multiset and move a median iterator. |
| 5 | Substring with Concatenation of All Words | Fixed window over words | https://leetcode.com/problems/substring-with-concatenation-of-all-words/ | Slide in steps of word length, for each offset. |
| 6 | Minimum Number of K Consecutive Bit Flips | Fixed window + flip queue | https://leetcode.com/problems/minimum-number-of-k-consecutive-bit-flips/ | Track active flips affecting the current index. |

## Revision Plan

| Day | What to do |
|---|---|
| Day 1 | Solve Easy 1, 2 and Medium 1, 2, 3. Write the fixed and variable templates from memory. |
| Day 3 | Re-solve Medium 1 and 2 without looking. Then Medium 4, 5, 6. |
| Day 7 | Medium 7, 8 and Hard 1 (monotonic deque). Explain amortized O(n) out loud. |
| Day 21 | Timed mock: Hard 2 (Minimum Window Substring) in 30 min + Hard 3. Re-do any problem you got wrong. |
