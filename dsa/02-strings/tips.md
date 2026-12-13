---
title: Strings – Tips & Tricks
type: tips
---

## Tips & Tricks

1. **Frequency array beats map.** For lowercase letters use `int cnt[26]` with `c - 'a'`. It's faster and simpler.
2. **Two pointers for palindromes.** Compare from both ends. Skip non-alphanumerics with `isalnum`, and compare `tolower`.
3. **Build strings efficiently.** Use `+=` or `push_back`, not `s = s + c` (that copies the whole string: O(n²) total).
4. **Anagram = same sorted string / same counts.** `sort(a) == sort(b)` is O(n log n), and count arrays are O(n).
5. **Split by spaces.** `stringstream ss(s); while (ss >> word)` handles multiple spaces for free.
6. **Common prefix.** Compare character by character against the first string, or sort and compare only the first and last strings.
7. **Remember.** `s.substr(pos, len)` takes a **length**, not an end index, and it copies the characters (O(len)).

> 💡 See also: [General problem-solving tips](../../guides/TIPS_AND_TRICKS.md)
