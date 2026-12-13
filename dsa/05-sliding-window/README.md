---
title: Sliding Window
slug: sliding-window
order: 5
week: "Week 4"
summary: Process every contiguous subarray or substring in O(n) by sliding a window and updating its state incrementally instead of recomputing it.
---

## What & Why

Many problems ask about **contiguous** pieces of an array or string: "maximum sum of k consecutive
elements", "longest substring without repeats", "smallest subarray with sum ≥ target".

The brute-force way looks at every subarray: O(n²) subarrays, often O(n) work each → O(n³) or O(n²).
A **sliding window** keeps two indices `left` and `right` that mark the current subarray
`[left, right]`. When the window moves, only **one element enters** and **one element leaves**,
so we update the answer in O(1) instead of recomputing it from scratch.

**Real-world analogy:** a train window. As the train moves, you don't re-look at the whole
landscape — one new tree appears on the right, one old tree disappears on the left.

```text
array:   2  1  5  1  3  2        k = 3
        [2  1  5] 1  3  2        sum = 8
         2 [1  5  1] 3  2        sum = 8 - 2 + 1 = 7     (drop 2, add 1)
         2  1 [5  1  3] 2        sum = 7 - 1 + 3 = 9
         2  1  5 [1  3  2]       sum = 9 - 5 + 2 = 6
```

Each slide costs O(1), so the whole scan is O(n).

## Core Concepts

**Window** – the contiguous range `[left, right]` (inclusive). Its length is `right - left + 1`.

**Window state** – whatever summary you need about the window: a running sum, a frequency
map/array, the count of distinct characters, a deque of candidates for the max, etc.
The whole trick is that this state can be updated when **adding** `a[right]` and when
**removing** `a[left]`.

**Two flavours:**

| Type | Window size | How it moves | Typical question |
|---|---|---|---|
| Fixed-size | exactly `k` | both ends move together by 1 | "max/avg/anything of every window of size k" |
| Variable-size | grows/shrinks | `right` always moves; `left` moves only when the window becomes invalid (or valid, for minimum problems) | "longest/shortest subarray such that ..." |

```text
Variable window ("longest valid"):

    left                 right
     |                     |
     v                     v
   [ a  b  c  a  b  c  b  b ]
     <------ window ------>

  1. Expand: right++ and add s[right] to the state.
  2. While the window is INVALID: remove s[left] from the state, left++.
  3. Now the window is valid → update answer with (right - left + 1).
```

**Why is it O(n) even with a nested `while`?** Each index enters the window once (when `right`
reaches it) and leaves at most once (when `left` passes it). Total pointer moves ≤ 2n. This is
called **amortized** analysis.

**When does sliding window work?** The validity condition must be **monotonic**: if a window
is invalid, every bigger window containing it is also invalid (or, for minimum problems, if a
window is valid, every bigger one is too). That holds for "sum ≥ target with positive numbers",
"at most k distinct characters", "no repeated characters". It **fails** for sums with negative
numbers — use prefix sums + hashing for those (see Subarray Sum Equals K).

## Operations & Complexity

| Operation | Time | Space | Notes |
|---|---|---|---|
| Fixed window of size k over n elements | O(n) | O(1) | build first window in O(k), then n−k O(1) slides |
| Variable window (longest/shortest) | O(n) | O(1) or O(Σ) | each index added once and removed once |
| Window with frequency map | O(n) | O(Σ) | Σ = alphabet size (26, 128, 256) |
| Window max/min with monotonic deque | O(n) | O(k) | each index pushed and popped at most once |
| Brute force over all subarrays | O(n²)–O(n³) | O(1) | what we are trying to beat |

## Patterns & Templates

### Pattern 1: Fixed-size window

**When to use:** the problem gives you the window size `k` ("every k consecutive", "subarray of length k").

```cpp
int fixedWindow(const vector<int>& a, int k) {
    int windowSum = 0, best = INT_MIN;
    for (int right = 0; right < (int)a.size(); right++) {
        windowSum += a[right];                 // element enters
        if (right >= k - 1) {                  // window has exactly k elements
            best = max(best, windowSum);       // use the window
            windowSum -= a[right - k + 1];     // element leaves (left = right-k+1)
        }
    }
    return best;
}
```

**Worked example:** `a = [2,1,5,1,3,2], k = 3` → windows sum to 8, 7, 9, 6 → answer **9**.

### Pattern 2: Variable window — longest valid

**When to use:** "longest / maximum length subarray/substring such that <condition>".

```cpp
int longestValid(const string& s) {
    vector<int> freq(256, 0);
    int left = 0, best = 0;
    for (int right = 0; right < (int)s.size(); right++) {
        freq[(unsigned char)s[right]]++;               // expand
        while (/* window invalid, e.g. */ freq[(unsigned char)s[right]] > 1) {
            freq[(unsigned char)s[left]]--;            // shrink
            left++;
        }
        best = max(best, right - left + 1);            // window valid here
    }
    return best;
}
```

**Worked example:** `s = "abcabcbb"` → longest window with no repeats is `"abc"` → **3**.

### Pattern 3: Variable window — shortest valid

**When to use:** "minimum length subarray such that <condition>". Shrink **while the window is
valid**, recording the answer each time.

```cpp
int shortestValid(const vector<int>& a, int target) {
    int left = 0, sum = 0, best = INT_MAX;
    for (int right = 0; right < (int)a.size(); right++) {
        sum += a[right];
        while (sum >= target) {                        // valid → try to shrink
            best = min(best, right - left + 1);
            sum -= a[left++];
        }
    }
    return best == INT_MAX ? 0 : best;
}
```

**Worked example:** `a = [2,3,1,2,4,3], target = 7` → `[4,3]` → **2**.

### Pattern 4: Fixed window with frequency match (anagram / permutation)

**When to use:** "does s contain a permutation/anagram of p?", "find all anagram start indices".
Keep a count array of size 26 for `p` and for the current window of length `|p|`; compare.

```cpp
vector<int> need(26), have(26);
for (char c : p) need[c - 'a']++;
for (int r = 0; r < (int)s.size(); r++) {
    have[s[r] - 'a']++;
    if (r >= (int)p.size()) have[s[r - p.size()] - 'a']--;   // keep length |p|
    if (have == need) { /* found an anagram ending at r */ }
}
```

### Pattern 5: Monotonic deque (window max/min)

**When to use:** "maximum/minimum of every window of size k". Store **indices** in a deque whose
values are decreasing; the front is always the max of the current window.

```cpp
deque<int> dq;                                   // indices, values decreasing
for (int i = 0; i < n; i++) {
    if (!dq.empty() && dq.front() <= i - k) dq.pop_front();   // out of window
    while (!dq.empty() && a[dq.back()] <= a[i]) dq.pop_back(); // useless candidates
    dq.push_back(i);
    if (i >= k - 1) result.push_back(a[dq.front()]);
}
```

**Worked example:** `[1,3,-1,-3,5,3,6,7], k = 3` → `[3,3,5,5,6,7]`.

## Common Pitfalls

- **Off-by-one in window length:** length is `right - left + 1`, not `right - left`.
- **Recording the answer at the wrong moment:** for "longest", record *after* shrinking back to
  valid; for "shortest", record *inside* the shrink loop while still valid.
- **Using sliding window with negative numbers** for sum conditions — the monotonic property
  breaks. Use prefix sum + hash map instead.
- **Using `if` instead of `while`** when shrinking — one step may not be enough to restore validity.
- **`char` as an array index:** `s[i]` can be negative for non-ASCII bytes; cast to `unsigned char`.
- **Forgetting to clean up the state** when an element leaves (decrement the frequency, remove
  the key when it reaches 0 if you count `map.size()` as "distinct").
- **Returning `INT_MAX`** when no valid window exists — usually the problem wants 0.

## Problems in this Topic

- [Maximum Sum Subarray of Size K](./problems/01-max-sum-subarray-size-k/) – the classic fixed window: add the new element, drop the old one.
- [Longest Substring Without Repeating Characters](./problems/02-longest-substring-without-repeating/) – variable window; shrink while a duplicate exists (or jump `left` using last-seen index).
- [Minimum Size Subarray Sum](./problems/03-minimum-size-subarray-sum/) – shortest valid window; shrink while sum ≥ target.
- [Permutation in String](./problems/04-permutation-in-string/) – fixed window of length |s1| with 26-letter frequency comparison.
- [Sliding Window Maximum](./problems/05-sliding-window-maximum/) – monotonic decreasing deque of indices.

## Checklist

- [ ] I can recognise a sliding-window problem from words like "contiguous", "subarray", "substring", "window of size k".
- [ ] I can write the fixed-size window template from memory without off-by-one errors.
- [ ] I can write the variable "longest valid" and "shortest valid" templates and explain where the answer is recorded.
- [ ] I can explain why the nested `while` loop is still O(n) overall (amortized analysis).
- [ ] I know when sliding window fails (negative numbers in sum problems) and what to use instead.
- [ ] I can maintain a frequency array/map as window state and compare two frequency arrays.
- [ ] I can implement the monotonic deque for window maximum/minimum.
