# DSA + System Design Study Repo

A structured path from Big-O to dynamic programming and system design. Each topic has:

- **Theory** with diagrams, complexity tables and reusable C++ templates
- **Problems**, each with an in-depth explanation, a dry-run table and a compilable `solution.cpp`
- **A practice set** (Easy / Medium / Hard, with links and hints)
- **Interview questions** with answers
- **Animated walkthroughs** for the core patterns, in the web app

> **New here?** Read [`web/content/guides/GETTING_STARTED.md`](web/content/guides/GETTING_STARTED.md), then open the web app's **★ Start Here** page. It shows one step at a time.
> Prefer a calendar? Use [`roadmap/ROADMAP.md`](web/content/roadmap/ROADMAP.md).

## Folder structure

```
DSA/
├── web/                          ← the Next.js app: deploy this folder
│   ├── content/                  ← ALL learning content (Markdown + C++/Java), rendered by the app
│   │   ├── dsa/                  ← 19 topics in study order (theory, problems, practice, interview, tips)
│   │   │   └── 01-arrays/
│   │   │       ├── README.md     ← theory, patterns, templates, checklist
│   │   │       ├── practice.md / interview.md / tips.md
│   │   │       └── problems/01-range-sum-query/{README.md, solution.cpp}
│   │   ├── FTP Plan/             ← ⚡ 244 FTP Career Plan questions (solution.cpp + Solution.java)
│   │   ├── practice-sheet/       ← concept-wise practice sheet (LeetCode + GFG links)
│   │   ├── faang/                ← FAANG prep: most-repeated questions + real interview practice
│   │   ├── system-design/        ← system design chapters
│   │   ├── roadmap/ROADMAP.md    ← 20-week plan
│   │   └── guides/               ← getting started, tips & tricks, motivation
│   ├── docs/                     ← content authoring specs
│   └── src/                      ← app code (pages, visualizers, focus timer)
├── my-practice/                  ← my earlier programs, organized by topic
└── resources/                    ← PDF guides & practice-question images
```

### Topics

| # | Topic | # | Topic |
|---|---|---|---|
| 00 | [Foundations (Big-O, STL)](web/content/dsa/00-foundations/) | 10 | [Stack & Queue](web/content/dsa/10-stack-queue/) |
| 01 | [Arrays](web/content/dsa/01-arrays/) | 11 | [Trees](web/content/dsa/11-trees/) |
| 02 | [Strings](web/content/dsa/02-strings/) | 12 | [Binary Search Tree](web/content/dsa/12-binary-search-tree/) |
| 03 | [Hashing](web/content/dsa/03-hashing/) | 13 | [Heaps](web/content/dsa/13-heaps/) |
| 04 | [Two Pointers](web/content/dsa/04-two-pointers/) | 14 | [Graphs](web/content/dsa/14-graphs/) |
| 05 | [Sliding Window](web/content/dsa/05-sliding-window/) | 15 | [Dynamic Programming](web/content/dsa/15-dynamic-programming/) |
| 06 | [Sorting](web/content/dsa/06-sorting/) | 16 | [Greedy](web/content/dsa/16-greedy/) |
| 07 | [Binary Search](web/content/dsa/07-binary-search/) | 17 | [Tries](web/content/dsa/17-tries/) |
| 08 | [Recursion & Backtracking](web/content/dsa/08-recursion-backtracking/) | 18 | [Bit Manipulation](web/content/dsa/18-bit-manipulation/) |
| 09 | [Linked List](web/content/dsa/09-linked-list/) | | |

## Run a solution

```bash
cd web/content/dsa/01-arrays/problems/04-maximum-subarray
g++ -std=c++17 -Wall solution.cpp -o sol && ./sol
```

## Run the web app

```bash
cd web
npm install
npm run dev        # http://localhost:3000
# or: npm run build && npm start
```

The app reads the Markdown, C++ and Java files in `web/content/` at build time, so the `web/` folder is all you need to deploy, so whatever you change here shows up there. It includes:

- **/learn** (★ Start Here): a guided path of 214 small steps, one at a time, from setting up C++ to system design. A bar at the bottom of each page says *✓ Done · Next step*.
- **/start**: getting started for complete beginners (setup, how lessons work, daily routine)
- **/roadmap**: the 20-week calendar plan
- **/dsa**: topics, with tabs for Theory, Problems, Practice Set and Interview Q&A. You can mark problems as solved; progress is saved in your browser.
- **/ftp**: ⚡ the FTP Career Plan (244 questions) in a neon theme, with a **C++ / Java switch** for solutions (remembered across pages), with a glowing Tips & Tricks box on every question and 58 questions with neon animations
- **/practice**: a concept-wise practice sheet with 263 problems in 21 concepts, Easy → Hard. Each has LeetCode and/or GFG links and a 📖 link to our explanation where we have one. It follows the concept order popularised by Striver's sheets and links to the official A2Z and SDE sheets.
- **/faang**: the ~45 questions that keep coming up at FAANG (start with the ⭐ Top 15), with a company filter, plus interview-day, practice-routine and behavioral guides
- **/focus**: 🌱 Focus Garden, a study timer where a potted plant grows and blooms as you focus, with optional calm focus sounds (rain, ocean, forest, brown noise, soft tones). Turn them on or off anytime, including from the 🔊 button in the top bar.
- **/visualizer**: 48 step-by-step animations (sorting, two pointers, sliding window, binary search, linked lists, stacks, trees, heaps, tries, BFS/DFS, Dijkstra, topological sort, union-find, KMP, Tower of Hanoi, DP tables, backtracking, …). Each has editable input, play/pause/step/scrub controls, adjustable speed, a highlighted code line, and a live view of the variables.
- **/system-design**: the system design guide, with Mermaid diagrams.

## Add a new problem

1. Create `web/content/dsa/NN-topic/problems/NN-slug/README.md` and `solution.cpp`, following [`web/docs/CONTENT_SPEC.md`](web/docs/CONTENT_SPEC.md).
2. If one of the existing animations fits, add `visualizer: <slug>` to the frontmatter. The slugs are listed in `web/src/viz/registry.ts`.
3. To create a new animation, add a `Visualizer` (a function that turns an input into a list of frames) under `web/src/viz/algorithms/` and register it.
