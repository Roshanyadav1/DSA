# DSA + System Design Study Repo

A structured path from Big-O to dynamic programming and system design. Each topic has:

- **Theory** with diagrams, complexity tables and reusable C++ templates
- **Problems**, each with an in-depth explanation, a dry-run table and a compilable `solution.cpp`
- **A practice set** (Easy / Medium / Hard, with links and hints)
- **Interview questions** with answers
- **Animated walkthroughs** for the core patterns, in the web app

> **New here?** Read [`guides/GETTING_STARTED.md`](guides/GETTING_STARTED.md), then open the web app's **★ Start Here** page. It shows one step at a time.
> Prefer a calendar? Use [`roadmap/ROADMAP.md`](roadmap/ROADMAP.md).

## Folder structure

```
DSA/
├── faang/                        ← FAANG prep: most-repeated questions + how real interviews work
├── FTP Plan/                     ← ⚡ all 244 DSA questions from FTP Career Plan.pdf, solved
├── roadmap/ROADMAP.md            ← 20-week plan with a progress tracker
├── dsa/                          ← one folder per topic, in study order
│   ├── 00-foundations/
│   ├── 01-arrays/
│   │   ├── README.md             ← theory, patterns, templates, checklist
│   │   ├── practice.md           ← practice set (Easy/Medium/Hard)
│   │   ├── interview.md          ← interview Q&A
│   │   └── problems/
│   │       └── 04-maximum-subarray/
│   │           ├── README.md     ← problem, intuition, approaches, dry run
│   │           └── solution.cpp  ← C++17 solution + runnable main()
│   ├── 02-strings/ … 18-bit-manipulation/
├── system-design/                ← chapters: fundamentals → building blocks → case studies → playbook
├── web/                          ← Next.js app that renders all of the above + visualizers
├── docs/                         ← content spec & topic plan (how to add content)
├── my-practice/                  ← my earlier programs, organized by topic
├── resources/                    ← PDF guides & practice-question images
└── guides/                       ← problem-solving tips & tricks, motivation
```

### Topics

| # | Topic | # | Topic |
|---|---|---|---|
| 00 | [Foundations (Big-O, STL)](dsa/00-foundations/) | 10 | [Stack & Queue](dsa/10-stack-queue/) |
| 01 | [Arrays](dsa/01-arrays/) | 11 | [Trees](dsa/11-trees/) |
| 02 | [Strings](dsa/02-strings/) | 12 | [Binary Search Tree](dsa/12-binary-search-tree/) |
| 03 | [Hashing](dsa/03-hashing/) | 13 | [Heaps](dsa/13-heaps/) |
| 04 | [Two Pointers](dsa/04-two-pointers/) | 14 | [Graphs](dsa/14-graphs/) |
| 05 | [Sliding Window](dsa/05-sliding-window/) | 15 | [Dynamic Programming](dsa/15-dynamic-programming/) |
| 06 | [Sorting](dsa/06-sorting/) | 16 | [Greedy](dsa/16-greedy/) |
| 07 | [Binary Search](dsa/07-binary-search/) | 17 | [Tries](dsa/17-tries/) |
| 08 | [Recursion & Backtracking](dsa/08-recursion-backtracking/) | 18 | [Bit Manipulation](dsa/18-bit-manipulation/) |
| 09 | [Linked List](dsa/09-linked-list/) | | |

## Run a solution

```bash
cd dsa/01-arrays/problems/04-maximum-subarray
g++ -std=c++17 -Wall solution.cpp -o sol && ./sol
```

## Run the web app

```bash
cd web
npm install
npm run dev        # http://localhost:3000
# or: npm run build && npm start
```

The app reads the Markdown and C++ files in this repo at build time, so whatever you change here shows up there. It includes:

- **/learn** (★ Start Here): a guided path of 214 small steps, one at a time, from setting up C++ to system design. A bar at the bottom of each page says *✓ Done · Next step*.
- **/start**: getting started for complete beginners (setup, how lessons work, daily routine)
- **/roadmap**: the 20-week calendar plan
- **/dsa**: topics, with tabs for Theory, Problems, Practice Set and Interview Q&A. You can mark problems as solved; progress is saved in your browser.
- **/ftp**: ⚡ the FTP Career Plan (244 questions) in a neon theme, with a glowing Tips & Tricks box on every question and 58 questions with neon animations
- **/faang**: the ~45 questions that keep coming up at FAANG (start with the ⭐ Top 15), with a company filter, plus interview-day, practice-routine and behavioral guides
- **/focus**: 🌱 Focus Garden, a study timer where a potted plant grows and blooms as you focus, with optional calm focus sounds (rain, ocean, forest, brown noise, soft tones). Turn them on or off anytime, including from the 🔊 button in the top bar.
- **/visualizer**: 48 step-by-step animations (sorting, two pointers, sliding window, binary search, linked lists, stacks, trees, heaps, tries, BFS/DFS, Dijkstra, topological sort, union-find, KMP, Tower of Hanoi, DP tables, backtracking, …). Each has editable input, play/pause/step/scrub controls, adjustable speed, a highlighted code line, and a live view of the variables.
- **/system-design**: the system design guide, with Mermaid diagrams.

## Add a new problem

1. Create `dsa/NN-topic/problems/NN-slug/README.md` and `solution.cpp`, following [`docs/CONTENT_SPEC.md`](docs/CONTENT_SPEC.md).
2. If one of the existing animations fits, add `visualizer: <slug>` to the frontmatter. The slugs are listed in `web/src/viz/registry.ts`.
3. To create a new animation, add a `Visualizer` (a function that turns an input into a list of frames) under `web/src/viz/algorithms/` and register it.
