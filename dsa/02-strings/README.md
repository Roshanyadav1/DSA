---
title: Strings
slug: strings
order: 2
week: "Week 2"
summary: Strings are arrays of characters — learn C++ string mechanics, frequency counting, two-pointer scans, tokenising and building output efficiently.
---

## What & Why

A **string** is a sequence of characters. In C++, `std::string` is essentially a
`vector<char>` with extra helpers (`substr`, `find`, `+=`, comparison operators). Almost every
array technique applies directly, plus a few string-specific tricks:

- characters map to small integers (`'a'` = 97), so a **26-slot array** is a perfect hash map;
- many problems are about **comparing** strings (palindrome, anagram, prefix);
- building output efficiently (avoid `s = s + x` in loops) matters for performance.

**Analogy:** a string is a train of lettered carriages. You can look at carriage `i` instantly,
walk inward from both ends (palindromes), or count how many carriages carry each letter (anagrams).

## Core Concepts

### Memory and indexing

```
 string s = "code";
 index:   0    1    2    3
        +----+----+----+----+-----+
        | c  | o  | d  | e  | \0  |   contiguous chars (+ terminator for c_str())
        +----+----+----+----+-----+
 s.size() == 4,  s[1] == 'o',  s.back() == 'e'
```

### Characters are numbers (ASCII)

| char | code | trick |
|---|---|---|
| `'0'`..`'9'` | 48..57 | `c - '0'` → digit value |
| `'A'`..`'Z'` | 65..90 | `c - 'A'` → 0..25 |
| `'a'`..`'z'` | 97..122 | `c - 'a'` → 0..25 |
| upper ↔ lower | differ by 32 | `tolower(c)`, `toupper(c)` |

Helpers from `<cctype>`: `isalpha`, `isdigit`, `isalnum`, `isspace`, `islower`, `isupper`.

### Mutability

`std::string` is **mutable** in C++ (unlike Java/Python), so in-place algorithms (reverse,
compress) are possible with O(1) extra space.

### Terminology

- **Substring:** contiguous (`"ode"` in `"code"`). **Subsequence:** ordered, not contiguous (`"cde"`).
- **Palindrome:** reads the same both ways (`"racecar"`).
- **Anagram:** same multiset of characters (`"listen"` / `"silent"`).
- **Prefix / suffix:** `s.substr(0, k)` / `s.substr(n - k)`.

## Operations & Complexity

| Operation | Time | Space | Notes |
|---|---|---|---|
| `s[i]`, `s.size()` | O(1) | O(1) | |
| `s += c` / `push_back` | O(1) amortised | O(1) | |
| `s = s + t` | O(n + m) | O(n + m) | creates a new string — avoid in loops |
| `s.substr(pos, len)` | O(len) | O(len) | copies |
| `s.find(t)` | O(n·m) worst | O(1) | KMP gives O(n + m) |
| `s == t`, `s < t` | O(min(n, m)) | O(1) | lexicographic |
| `reverse(s.begin(), s.end())` | O(n) | O(1) | |
| `sort(s.begin(), s.end())` | O(n log n) | O(log n) | counting sort O(n + 26) for letters |
| `to_string(x)`, `stoi(s)` | O(digits) | O(digits) | |
| `stringstream` tokenise | O(n) | O(n) | splits on whitespace |

## Patterns & Templates

### Pattern 1: Frequency Array (26 counters)

**When to use:** anagrams, "first unique character", ransom note, permutation checks — whenever
only the *count* of each character matters.

```cpp
int cnt[26] = {0};
for (char c : s) cnt[c - 'a']++;
for (char c : t) cnt[c - 'a']--;
bool anagram = all_of(cnt, cnt + 26, [](int x){ return x == 0; });
```

**Worked example:** `s = "anagram"`, `t = "nagaram"` → after both loops every counter is 0 → anagram.
For general characters (Unicode/ASCII) use `int cnt[256]` or `unordered_map<char,int>`.

### Pattern 2: Two Pointers from Both Ends

**When to use:** palindromes, reversing, comparing symmetric positions.

```cpp
int l = 0, r = (int)s.size() - 1;
while (l < r) {
    if (s[l] != s[r]) return false;
    l++; r--;
}
return true;
```

**Worked example:** `"racecar"`: (r,r) (a,a) (c,c) → pointers meet at `'e'` → palindrome.

### Pattern 3: Tokenising (split into words)

**When to use:** reverse words, word frequency, parsing sentences.

```cpp
stringstream ss(s);
string word;
vector<string> words;
while (ss >> word) words.push_back(word);   // >> skips any amount of whitespace
```

**Worked example:** `"  the sky  is blue "` → `["the", "sky", "is", "blue"]`.

### Pattern 4: Build with `+=` / Read-Write Pointers

**When to use:** constructing an answer string, run-length encoding, in-place compression.

```cpp
string out;
out.reserve(s.size());                  // optional: avoid reallocations
for (int i = 0; i < n; ) {
    int j = i;
    while (j < n && s[j] == s[i]) j++;  // [i, j) is one run
    out += s[i];
    if (j - i > 1) out += to_string(j - i);
    i = j;
}
```

**Worked example:** `"aabccc"` → runs `aa`, `b`, `ccc` → `"a2bc3"`.

### Pattern 5: Vertical Scan / Character-by-character Comparison

**When to use:** longest common prefix, comparing many strings at the same index.

```cpp
for (int i = 0; i < (int)strs[0].size(); i++)
    for (auto& s : strs)
        if (i == (int)s.size() || s[i] != strs[0][i]) return strs[0].substr(0, i);
return strs[0];
```

## Common Pitfalls

- **`s = s + c` in a loop** → O(n²). Use `s += c` or `push_back`.
- **`c - 'a'` on uppercase/digits** → negative index. Normalise with `tolower` or check `isalpha`.
- **`isalnum(c)` with negative `char`** (non-ASCII) is undefined → cast: `isalnum((unsigned char)c)`.
- **`substr(start, end)`** — the second argument is a *length*.
- **`s.size() - 1` on empty string** → unsigned underflow.
- **Comparing `char` to `"a"`** (a C-string) instead of `'a'`.
- **Forgetting multiple / leading / trailing spaces** when splitting words.
- **`string::npos`** from `find` is a huge unsigned number, not -1 — compare with `npos`.

## Problems in this Topic

- [01 – Valid Palindrome](./problems/01-valid-palindrome/) — two pointers, skip non-alphanumerics, compare lowercase.
- [02 – Valid Anagram](./problems/02-valid-anagram/) — 26-counter frequency array.
- [03 – Longest Common Prefix](./problems/03-longest-common-prefix/) — vertical scan column by column.
- [04 – Reverse Words in a String](./problems/04-reverse-words-in-string/) — reverse all, then reverse each word.
- [05 – String Compression](./problems/05-string-compression/) — read/write pointers over runs.

## Checklist

- [ ] I can convert between chars and indices (`c - 'a'`, `c - '0'`) without bugs.
- [ ] I can check palindromes with two pointers, skipping unwanted characters.
- [ ] I can solve anagram-type problems with a 26-element count array.
- [ ] I can split a sentence into words with `stringstream` and handle extra spaces.
- [ ] I know why `s = s + c` is slow and `s += c` is fast.
- [ ] I can do in-place string edits with read/write pointers.
- [ ] I know the cost of `substr`, `find`, and string comparison.
