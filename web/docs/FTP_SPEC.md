# FTP Plan – Content Specification
> All paths below are relative to `web/content/`.


Source: the DSA section (pages 13–20) of `FTP Career Plan.pdf`. 244 questions in 10 sections (#63 is missing from the PDF).
The web app parses these files, so the frontmatter keys and H2 names must match exactly.

```
FTP Plan/
  README.md                       # written by the lead (do not edit)
  NN-section/
    README.md                     # section overview (you write it)
    NNN-problem-slug/
      README.md                   # skeleton frontmatter exists, you complete it
      solution.cpp                # you write it
```

## Problem README

The skeleton already has frontmatter: `title`, `number`, `slug`, `level`, and optionally `visualizer` and `related`.
**Keep those keys and values exactly as they are** (don't change the title or slug, and don't add or remove `visualizer` or `related`). **Add** these keys:

```yaml
difficulty: Easy            # Easy | Medium | Hard
patterns: [two-pointers]    # 1-3 kebab-case pattern names
link: https://leetcode.com/problems/...   # best real practice link (LeetCode, else GFG)
```

Replace the `TODO` body with these H2 sections, in this order:

1. `## Problem`: a clear statement in your own words (with input/output format)
2. `## Example`: one or two examples in a ```text block
3. `## Approach`: the intuition first (*why* this works), then numbered steps. If a brute force exists, name it in one line with its complexity, then give the optimal approach.
4. `## Dry Run`: a short Markdown table tracing the main variables on the example
5. `## Complexity`: time and space, each with a one-line justification
6. `## Edge Cases`: a bullet list
7. `## Tips & Tricks`: 3-5 bullets on how to *recognize* and *remember* this problem, plus common mistakes
8. `## Interview Follow-ups`: 2-4 bullets (variations and harder versions)

If `related:` is set, put this line right after the frontmatter, before `## Problem`:
`> 📖 Full deep-dive with more approaches: [<Title of that problem>](../../../<related path>/)`
In that case keep the README compact, since the deep-dive already exists. Still include all sections.

Length guide: 60–140 lines. Be accurate and concrete, and avoid filler.

## solution.cpp

- C++17, `#include <bits/stdc++.h>` (add `#include <random>` if you use it), `using namespace std;`
- Header comment: `// #<number> <title>`, then the approach and the time/space complexity
- One function or class implementing the solution, plus a `main()` that runs the README example(s) and prints `expected vs got`
- For design problems (LRU, LFU, Twitter, …), implement the class and demo the operations in `main()`
- Comment the non-obvious lines
- Must compile and run cleanly: `g++ -std=c++17 -Wall -Wextra <file> -o /tmp/x && /tmp/x` (no warnings; must not read stdin)

## Section README

```yaml
---
title: Arrays
slug: arrays
order: 1
summary: One sentence.
---
```
H2 sections:
1. `## Overview`: what this section trains, and the key patterns (bullets)
2. `## Problems`: a table `| # | Problem | Level | Difficulty | Pattern | Animated |` with one row per problem. Link the problem name to its folder (`./NNN-slug/`). Put ▶ in the Animated column if the problem has `visualizer`.
3. `## Study Order & Tips`: the suggested order and 5-8 tips for the section
