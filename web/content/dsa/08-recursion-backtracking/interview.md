---
title: Recursion & Backtracking – Interview Questions
type: interview
---

## Conceptual Questions

### Q1. What are the essential parts of a recursive function?
A **base case** that returns without recursing, and a **recursive case** that calls the function on a
strictly smaller input and combines the result. Every execution path must eventually hit a base case.

### Q2. What happens on the call stack during recursion?
Each call pushes a frame holding its parameters, locals and return address. Frames pop in reverse
order (LIFO) as calls return. Maximum simultaneous frames = recursion depth = extra space used.

### Q3. What causes a stack overflow and how do you avoid it?
Recursion that's too deep (missing base case, or legitimately deep like 10⁶ levels) exhausts the
fixed-size stack. Fix the base case, reduce depth (divide and conquer), or convert to iteration with
an explicit stack.

### Q4. How do you analyse the time complexity of a recursive function?
Draw the recursion tree: total time = Σ work over all nodes. For `T(n) = 2T(n−1) + O(1)` → O(2ⁿ);
for `T(n) = 2T(n/2) + O(n)` → O(n log n) (Master Theorem). Space is usually the tree height.

### Q5. What is backtracking? How is it different from plain recursion?
Backtracking is recursion over a **decision tree** where you build a candidate incrementally, abandon
it as soon as it can't succeed (pruning), and **undo** the last choice to try alternatives. Plain
recursion just reduces a problem; backtracking explores and restores shared state.

### Q6. Explain the choose / explore / un-choose template.
For each available choice: **choose** (modify shared state, e.g. `path.push_back(x)`), **explore**
(recurse), then **un-choose** (restore state, `path.pop_back()`). Restoring lets sibling branches
start from the same state without copying.

### Q7. What is pruning and why does it matter?
Cutting branches that cannot lead to a valid answer (sum exceeds target, attacked queen). It doesn't
change worst-case big-O in theory but often makes exponential searches fast enough in practice.

### Q8. How do you avoid duplicate results when the input contains duplicates?
Sort the input; at the same recursion level skip a candidate equal to the previous one
(`if (i > start && nums[i] == nums[i-1]) continue;`). For permutations, skip if the previous equal
element is not used.

### Q9. Subsets vs combinations vs permutations — complexities?
Subsets: 2ⁿ results → O(n·2ⁿ). Combinations of size k: C(n,k) results → O(k·C(n,k)).
Permutations: n! results → O(n·n!). The extra factor is the cost of copying each result.

### Q10. When should recursion become dynamic programming?
When the recursion tree has **overlapping subproblems** (same arguments computed repeatedly) and
**optimal substructure**. Memoize results by state → time becomes O(#states × work per state).

### Q11. What is tail recursion?
A recursive call that is the very last action of the function, so no work remains after it returns.
Some compilers optimise it into a loop (C++ compilers may at -O2, but it's not guaranteed).

## Coding Questions Asked Frequently

| Problem | Companies | Key idea |
|---|---|---|
| Subsets / Subsets II | Meta, Amazon, Bloomberg | Take/skip; skip duplicates at same level |
| Permutations | Microsoft, LinkedIn, Meta | `used[]` + choose/un-choose |
| Combination Sum | Airbnb, Amazon, Uber | Start index, reuse with `i`, prune when > remain |
| Generate Parentheses | Google, Amazon, Meta | open < n, close < open |
| Word Search | Amazon, Microsoft, Meta, Snap | Grid DFS, mark/unmark cell |
| N-Queens | Amazon, Google, Apple | Column + two diagonal sets |
| Letter Combinations of a Phone Number | Amazon, Google, Uber | One level per digit |

## How to Talk Through It

1. **Describe the decision tree first:** "At each level I decide X; each leaf is one candidate."
   Draw two levels on the whiteboard.
2. **State the base case** explicitly before writing the loop.
3. **Name your state** (path, used[], board) and say you will restore it after each branch.
4. **Mention pruning** you'll apply and why it's safe.
5. **Give complexity by counting leaves × cost per leaf** (e.g., 2ⁿ subsets × O(n) copy).
6. **Handle duplicates** proactively: ask "can the input contain duplicates?"
7. If the interviewer asks to optimise, check for **overlapping subproblems → memoization**.
