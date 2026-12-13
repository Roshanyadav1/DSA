---
title: Two Pointers
slug: two-pointers
order: 4
week: "Week 4"
summary: Use two indices that move toward each other or in the same direction to replace nested loops with a single O(n) pass.
---

## What & Why

The **two pointers** technique keeps two indices into a sequence and moves them according to a rule,
so that every step **eliminates** some candidates for good. Because each pointer only moves in one
direction, the total number of moves is at most `2n` → **O(n)** instead of the O(n²) of checking all
pairs.

**Analogy:** two people searching a sorted bookshelf for two books whose page counts add up to 500.
One starts at the thinnest book, the other at the thickest. Too many pages? The person at the thick
end steps inward. Too few? The person at the thin end steps inward. They never need to go back.

It shines on **sorted arrays**, **palindromes**, **in-place array edits**, and **linked lists**
(fast/slow pointers).

## Core Concepts

### Three flavours

```
 1) Opposite ends (converging)            2) Same direction (read / write)
    l ->                     <- r            w ->
   [1, 2, 3, 4, 6, 8, 9, 11]                 r ---->
    move l or r based on a comparison       [0, 0, 1, 1, 1, 2, 2]
                                            r scans; w marks where the next kept item goes

 3) Fast / slow (different speeds)
    slow -> 1 step, fast -> 2 steps
    used for cycle detection, finding the middle (Linked List topic)
```

### Why converging pointers are correct (sorted pair sum)

With `a` sorted and `sum = a[l] + a[r]`:

- `sum > target` → `a[r]` is too big **even with the smallest remaining partner** `a[l]`, so `r`
  can't be in any answer → `r--`.
- `sum < target` → `a[l]` is too small **even with the largest remaining partner** `a[r]` → `l++`.

Each move discards a whole row/column of the (l, r) pair matrix, which is why no pair is missed.

```
         r=0  1  2  3  4
   l=0   .   .   .   .   ?      sum too big at (0,4)? -> whole column 4 is too big for l>=0
   l=1       .   .   .   x
   l=2           .   .   x
   ...
```

### Signals that suggest two pointers

- The input is **sorted** (or you can sort it without losing what you need).
- You need a **pair / triplet** satisfying a sum or comparison.
- "**In place**", "**O(1) extra space**", "remove", "partition".
- Symmetry: palindromes, reversing.
- Answer depends on the **two ends** (container with most water, trapping rain water).

## Operations & Complexity

| Pattern | Time | Space | Notes |
|---|---|---|---|
| Converging pair search on sorted array | O(n) | O(1) | O(n log n) if you must sort first |
| Read/write compaction | O(n) | O(1) | stable (keeps order) |
| 3Sum (sort + converging) | O(n²) | O(1) extra | vs O(n³) brute force |
| kSum | O(n^(k−1)) | O(k) recursion | |
| Palindrome check | O(n) | O(1) | |
| Merge two sorted arrays | O(n + m) | O(n + m) | or O(1) filling from the back |
| Dutch national flag (3-way partition) | O(n) | O(1) | three pointers |

## Patterns & Templates

### Pattern 1: Converging Pointers on a Sorted Array

**When to use:** pair with given sum/difference in a sorted array; 3Sum after fixing one element.

```cpp
int l = 0, r = n - 1;
while (l < r) {
    int sum = a[l] + a[r];
    if (sum == target) return {l, r};
    else if (sum < target) l++;   // need bigger -> move left pointer right
    else r--;                     // need smaller -> move right pointer left
}
```

**Worked example:** `a = [2, 7, 11, 15]`, target 9: (2+15=17 → r--), (2+11=13 → r--), (2+7=9 ✓).

### Pattern 2: Read / Write Pointers (in-place filter)

**When to use:** remove duplicates, remove an element, move zeroes — keep order, O(1) space.

```cpp
int w = 0;
for (int r = 0; r < n; r++)
    if (shouldKeep(a, r, w)) a[w++] = a[r];
return w;    // new length
```

**Worked example (dedupe sorted):** keep `a[r]` if `w == 0 || a[r] != a[w-1]`:
`[1,1,2,3,3]` → `[1,2,3,…]`, length 3.

### Pattern 3: Greedy Move of the Weaker Side

**When to use:** answers limited by the **smaller** of two ends — Container With Most Water,
Trapping Rain Water.

```cpp
int l = 0, r = n - 1, best = 0;
while (l < r) {
    best = max(best, min(h[l], h[r]) * (r - l));
    if (h[l] < h[r]) l++; else r--;   // the shorter wall limits; moving the taller can't help
}
```

**Worked example:** `h = [1,8,6,2,5,4,8,3,7]` → best area 49 between indices 1 and 8.

### Pattern 4: Fix One + Two Pointers (kSum)

**When to use:** triplets/quadruplets with a target sum.

```cpp
sort(a.begin(), a.end());
for (int i = 0; i < n; i++) {
    if (i > 0 && a[i] == a[i-1]) continue;          // skip duplicate anchors
    int l = i + 1, r = n - 1;
    while (l < r) { /* Pattern 1 with target - a[i]; skip duplicates after a hit */ }
}
```

### Pattern 5: Merge Two Sorted Sequences

**When to use:** merge sorted arrays/lists, intersection of sorted arrays.

```cpp
int i = 0, j = 0;
while (i < n && j < m) out.push_back(a[i] <= b[j] ? a[i++] : b[j++]);
while (i < n) out.push_back(a[i++]);
while (j < m) out.push_back(b[j++]);
```

## Common Pitfalls

- **Using converging pointers on unsorted data** — correctness depends on sortedness.
- **`while (l <= r)` vs `while (l < r)`** — for pairs you need two *distinct* elements → `l < r`.
- **Infinite loops** — every iteration must move at least one pointer.
- **Duplicate results** in 3Sum — skip equal anchors *and* equal `l`/`r` values after a match.
- **Overflow** in `a[l] + a[r]` or area products → `long long` when values are large.
- **Sorting destroys original indices** — if indices are required (Two Sum on unsorted input), sort
  `(value, index)` pairs or use hashing instead.
- **Off-by-one with read/write pointers** — the return value is the *count* `w`, not `w − 1`.

## Problems in this Topic

- [01 – Remove Duplicates from Sorted Array](./problems/01-remove-duplicates-sorted-array/) — write pointer keeps first of each value.
- [02 – Two Sum II (Sorted)](./problems/02-two-sum-ii-sorted/) — converging pointers; move based on sum vs target.
- [03 – Container With Most Water](./problems/03-container-with-most-water/) — always move the shorter wall.
- [04 – 3Sum](./problems/04-three-sum/) — sort, fix one, two-pointer the rest, skip duplicates.
- [05 – Trapping Rain Water](./problems/05-trapping-rain-water/) — process the side with the smaller max.

## Checklist

- [ ] I can explain *why* converging pointers never miss the answer on sorted input.
- [ ] I can write the read/write compaction template and return the correct length.
- [ ] I can solve 3Sum in O(n²) with no duplicate triplets.
- [ ] I can justify moving the shorter wall in Container With Most Water.
- [ ] I can solve Trapping Rain Water with O(1) extra space.
- [ ] I recognise two-pointer signals: sorted, pairs, in place, two ends.
- [ ] I know when to prefer hashing instead (unsorted + need original indices).
