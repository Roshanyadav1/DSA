# Content Specification
> All paths below are relative to `web/content/`.


All learning content lives in plain Markdown + C++ so it is readable directly in the repo
**and** rendered by the Next.js app in `web/`. Follow this spec exactly — the web app parses it.

## Folder layout

```
dsa/
  NN-topic-slug/
    README.md          # theory (frontmatter: type: topic)
    practice.md        # practice set
    interview.md       # interview questions with answers
    tips.md            # pattern-specific tips & tricks (numbered list under ## Tips & Tricks)
    problems/
      NN-problem-slug/
        README.md      # explanation (frontmatter: type: problem)
        solution.cpp   # compilable C++17 solution with a small main() demo
guides/
  TIPS_AND_TRICKS.md   # general problem-solving method & cheat sheets
  MOTIVATION.md        # quotes (blockquotes under ## Quotes) + study habits
system-design/
  NN-chapter-slug.md   # frontmatter: type: system-design
```

`NN` is a two-digit order prefix (`01`, `02`, ...). Slugs are kebab-case.

## Topic `README.md`

```yaml
---
title: Arrays
slug: arrays
order: 1
week: "Week 1-2"
summary: One sentence describing the topic.
---
```

Sections (H2, in this order):
1. `## What & Why` – intuition, real-world analogy
2. `## Core Concepts` – memory model, terminology, ASCII diagrams welcome
3. `## Operations & Complexity` – Markdown table: operation | time | space | notes
4. `## Patterns & Templates` – each pattern: when to use, C++ template in ```cpp block, a small worked example
5. `## Common Pitfalls`
6. `## Problems in this Topic` – bullet list linking to `./problems/NN-slug/` with one-line hint
7. `## Checklist` – `- [ ]` items "I can ..."

## `practice.md`

```yaml
---
title: Arrays – Practice Set
type: practice
---
```
Three H2 sections `## Easy`, `## Medium`, `## Hard`. Each is a table:
`| # | Problem | Pattern | Link | Hint |` with 5-8 rows (real LeetCode / GFG URLs).
End with `## Revision Plan` (spaced repetition: day 1, 3, 7, 21).

## `interview.md`

```yaml
---
title: Arrays – Interview Questions
type: interview
---
```
- `## Conceptual Questions` – 8-12 questions. Each as `### Q1. question?` followed by a concise
  answer paragraph (+ code/table if useful).
- `## Coding Questions Asked Frequently` – table `| Problem | Companies | Key idea |`
- `## How to Talk Through It` – tips for communicating this topic in an interview.

## Problem `README.md`

```yaml
---
title: Two Sum
slug: two-sum
difficulty: Easy          # Easy | Medium | Hard
order: 1
patterns: [hashing, array]
companies: [Amazon, Google]
leetcode: https://leetcode.com/problems/two-sum/
visualizer: two-sum-hashmap   # ONLY if assigned in the task list; else omit the key
---
```
Sections (H2, in this order):
1. `## Problem` – statement in your own words
2. `## Examples` – 2-3 examples in ```text blocks with Input / Output / Explanation
3. `## Constraints`
4. `## Intuition` – how to think about it; what clue in the statement suggests the pattern
5. `## Approach 1: Brute Force` – idea + complexity
6. `## Approach 2: Optimal` – numbered steps
7. `## Dry Run` – a table tracing variables step by step on Example 1
8. `## Complexity` – time & space with justification
9. `## Edge Cases`
10. `## Follow-ups & Interview Tips`
11. `## Related Problems`

Do NOT paste the full solution in README – the web app shows `solution.cpp` automatically.
(Short snippets inside approaches are fine.)

## `solution.cpp`

- C++17, `#include <bits/stdc++.h>` is OK, `using namespace std;`
- A `class Solution` (LeetCode style) **plus** a `main()` that runs the examples and prints results.
- Comment every non-obvious line. Header comment: problem name, approach, time/space.
- Must compile: `g++ -std=c++17 -Wall solution.cpp -o /tmp/x && /tmp/x`

## System design chapter

```yaml
---
title: Load Balancing
slug: load-balancing
order: 6
section: Building Blocks     # Fundamentals | Building Blocks | Case Studies | Interview Playbook
summary: One sentence.
---
```
Use H2 sections, tables for trade-offs, and diagrams in ```mermaid code blocks
(flowchart / sequenceDiagram). Keep mermaid syntax simple (quote labels containing
punctuation: `A["API Gateway (Kong)"]`). End each chapter with `## Interview Questions`
(Q + short answer) and `## Key Takeaways`.
