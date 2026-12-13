# My Practice (earlier work, organized)

These are the programs I wrote before this repo had a structured curriculum. They're grouped by topic and renamed to kebab-case, and each section links to the matching topic in [`../dsa`](../web/content/dsa/).

> ⚠️ = doesn't compile yet (work in progress). Re-solving these after studying the linked topic is good practice.

| Folder | What's inside | Continue with |
|---|---|---|
| [01-cpp-basics](01-cpp-basics/) | loops, input/output, type modifiers, calculator, leap year, simple interest | [00 Foundations](../web/content/dsa/00-foundations/) |
| [02-oop](02-oop/) | classes, abstract classes, headers (`Shape`, `Circle`, `Rectangle`), a Java class | – |
| [03-math](03-math/) | HCF/GCD (iterative + recursive), LCM, Armstrong numbers, Fibonacci | [00 Foundations](../web/content/dsa/00-foundations/) |
| [04-stl](04-stl/) | vector, list, deque, stack, queue, map, set, unordered_map/set, string | [00 Foundations → STL](../web/content/dsa/00-foundations/) |
| [05-arrays](05-arrays/) | sums, min/max, second largest, reverse, rotate, subarrays, intervals, pattern problems | [01 Arrays](../web/content/dsa/01-arrays/) |
| [06-searching](06-searching/) | linear search, binary search (iterative + recursive) | [07 Binary Search](../web/content/dsa/07-binary-search/) |
| [07-strings-and-hashing](07-strings-and-hashing/) | palindrome, anagram, pangram, reverse vowels, contains duplicate, two sum, shortest word distance | [02 Strings](../web/content/dsa/02-strings/), [03 Hashing](../web/content/dsa/03-hashing/) |
| [NOTES.md](NOTES.md) | personal reminders | – |

## Work in progress ⚠️

| File | Compare with |
|---|---|
| `02-oop/abstract-class.cpp` (+ `Circle.h`) | missing `;` after a member declaration in `Circle.h`; `area` is not declared |
| `05-arrays/merge-overlapping-intervals.cpp` | [Merge Intervals](../web/content/dsa/01-arrays/problems/06-merge-intervals/) |
| `05-arrays/rotate-k-times.cpp` | [Rotate Array](../web/content/dsa/01-arrays/problems/05-rotate-array/) |
| `07-strings-and-hashing/two-sum.cpp` | [Two Sum](../web/content/dsa/03-hashing/problems/01-two-sum/) |

## What was removed
- All compiled binaries (`*.exe` and the unnamed executables). They're build output; rebuild with `g++ file.cpp -o file`. `.gitignore` now keeps them out of the repo.
- An empty file (`APRACTICE/1.cpp`), two hello-world programs, and two exact-purpose duplicates: `sample/fabbo.cpp` (same as `fibonacci-series.cpp`) and `APRACTICE/binaryserch.cpp` (same as `06-searching/binary-search.cpp`). All of them are still in git history.

Reference material (PDF guides, photos of practice questions) is now in [`../resources`](../resources/).
