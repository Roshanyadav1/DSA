---
title: "Job Sequencing Problem"
number: 233
slug: 233-job-sequencing-problem
level: Greedy & Scheduling
difficulty: Medium
patterns: [greedy, sorting, disjoint-set]
link: https://www.geeksforgeeks.org/problems/job-sequencing-problem-1587115620/1
---

## Problem

There are `n` jobs. Job `i` has a `deadline[i]` and a `profit[i]`. Each job takes exactly **1 unit of time**, only one job can run at a time, and a job earns its profit only if it finishes **by its deadline**. Time slots are `1, 2, 3, …`. Find the **number of jobs done** and the **maximum total profit**.

Output: `{count, maxProfit}`.

## Example

```text
Input:  (id, deadline, profit) = (1,4,20) (2,1,10) (3,1,40) (4,1,30)
Output: {2, 60}
Explanation: Do job 3 in slot 1 (40) and job 1 in slot 4 (or any free slot ≤ 4) (20).
```

```text
Input:  deadline = [2,1,2,1,1], profit = [100,19,27,25,15]
Output: {2, 127}     (jobs with profit 100 and 27)
```

## Approach

**Intuition:** Consider the most profitable job first. It should be scheduled if any slot is still free. Place it in the **latest** free slot on or before its deadline, which leaves earlier slots for jobs with tighter deadlines. If no slot ≤ deadline is free, skip it. An exchange argument shows this greedy is optimal: replacing a chosen job with a cheaper one never helps.

Brute force: try all subsets of jobs and check feasibility. That is O(2ⁿ · n log n).

1. Sort jobs by profit, descending.
2. Keep slot occupancy for `1..maxDeadline`.
3. For each job, find the latest free slot `s ≤ deadline`. If `s ≥ 1`, take the job and mark `s` used.
4. Finding `s`: scanning down is O(maxDeadline) per job. Using **DSU**, `parent[t]` points to the latest free slot ≤ t, and after filling `s` we set `parent[s] = s − 1`. Each lookup is then nearly O(1).

## Dry Run

Sorted by profit: (3,1,40), (4,1,30), (1,4,20), (2,1,10).

| Job | Deadline | Latest free slot ≤ d | Action | Count | Profit |
|-----|----------|----------------------|--------|-------|--------|
| 3 | 1 | 1 | take, slot 1 used | 1 | 40 |
| 4 | 1 | none (0) | skip | 1 | 40 |
| 1 | 4 | 4 | take, slot 4 used | 2 | 60 |
| 2 | 1 | none | skip | 2 | 60 |

## Complexity

- **Time:** O(n log n) for the sort. Slot finding is O(n · D) with a scan, or O(n · α(D)) with DSU.
- **Space:** O(D), where D is the max deadline, for the slot array or DSU parent array.

## Edge Cases

- All deadlines are 1: only the single most profitable job is done.
- Deadlines larger than `n`: cap D at `n`, because at most n jobs can ever run.
- Equal profits: any order works and the total profit is the same.
- Deadline 0 (if allowed): the job can never be done.

## Tips & Tricks

- "Unit-time jobs, deadlines, maximize profit": sort by profit and place each job in the **latest free slot**.
- Picture a calendar filled from the back. Remember "most valuable first, as late as possible".
- The DSU trick ("find the next free slot to the left") also solves parking or seat allocation problems.
- Common mistake: sorting by deadline. That is the strategy for *count* problems, not *profit* problems.
- Alternative: sort by deadline and use a min-heap of profits, popping the smallest whenever the heap size exceeds the deadline.

## Interview Follow-ups

- Jobs have different durations: weighted interval scheduling (DP plus binary search, LeetCode 1235).
- Return the actual schedule (which job sits in each slot).
- Maximise the number of courses with durations (LeetCode 630, *Course Schedule III*, uses a max-heap).
- Minimise the total penalty for missed deadlines instead (the same greedy with the problem reframed).
