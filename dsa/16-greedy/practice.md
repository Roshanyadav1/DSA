---
title: Greedy Algorithms – Practice Set
type: practice
---

## Easy

| # | Problem | Pattern | Link | Hint |
|---|---|---|---|---|
| 1 | Assign Cookies | Sort + two pointers | https://leetcode.com/problems/assign-cookies/ | Smallest cookie that satisfies the least greedy child |
| 2 | Lemonade Change | Simulation greedy | https://leetcode.com/problems/lemonade-change/ | Give a $10 before two $5s for a $20 |
| 3 | Best Time to Buy and Sell Stock | Running min | https://leetcode.com/problems/best-time-to-buy-and-sell-stock/ | Track min price so far |
| 4 | Maximum Units on a Truck | Sort by value | https://leetcode.com/problems/maximum-units-on-a-truck/ | Load boxes with most units first |
| 5 | Minimum Cost to Move Chips to The Same Position | Parity greedy | https://leetcode.com/problems/minimum-cost-to-move-chips-to-the-same-position/ | Move by 2 is free; count odds vs evens |
| 6 | Split a String in Balanced Strings | Running balance | https://leetcode.com/problems/split-a-string-in-balanced-strings/ | Cut whenever balance hits 0 |

## Medium

| # | Problem | Pattern | Link | Hint |
|---|---|---|---|---|
| 1 | Jump Game | Farthest reach | https://leetcode.com/problems/jump-game/ | Fail if `i > far` |
| 2 | Jump Game II | BFS-like levels | https://leetcode.com/problems/jump-game-ii/ | Jump when you reach the current level's end |
| 3 | Non-overlapping Intervals | Sort by end | https://leetcode.com/problems/non-overlapping-intervals/ | n − max kept |
| 4 | Minimum Number of Arrows to Burst Balloons | Sort by end | https://leetcode.com/problems/minimum-number-of-arrows-to-burst-balloons/ | Shoot at the end of the first balloon |
| 5 | Gas Station | Running balance | https://leetcode.com/problems/gas-station/ | Reset start when tank < 0 |
| 6 | Partition Labels | Last occurrence | https://leetcode.com/problems/partition-labels/ | Extend cut to max last index seen |
| 7 | Task Scheduler | Counting / heap | https://leetcode.com/problems/task-scheduler/ | `(maxFreq-1)*(n+1) + countOfMax` |
| 8 | Boats to Save People | Sort + two pointers | https://leetcode.com/problems/boats-to-save-people/ | Pair heaviest with lightest if possible |

## Hard

| # | Problem | Pattern | Link | Hint |
|---|---|---|---|---|
| 1 | Candy | Two passes | https://leetcode.com/problems/candy/ | Left-to-right then right-to-left, take max |
| 2 | Minimum Number of Refueling Stops | Max-heap | https://leetcode.com/problems/minimum-number-of-refueling-stops/ | Refuel retroactively from the biggest station passed |
| 3 | IPO | Two heaps | https://leetcode.com/problems/ipo/ | Unlock affordable projects, take most profitable |
| 4 | Course Schedule III | Sort + max-heap | https://leetcode.com/problems/course-schedule-iii/ | Sort by deadline; drop longest when late |
| 5 | Minimum Number of Taps to Open to Water a Garden | Interval cover | https://leetcode.com/problems/minimum-number-of-taps-to-open-to-water-a-garden/ | Convert to Jump Game II |
| 6 | Job Sequencing Problem | Sort by profit + slots | https://www.geeksforgeeks.org/problems/job-sequencing-problem-1587115620/1 | Place each job in the latest free slot before its deadline |

## Revision Plan

| Day | What to do |
|---|---|
| Day 1 | Solve the 4 topic problems. For each, write a 2–3 line exchange-argument proof in a comment. |
| Day 3 | Re-solve Jump Game and Gas Station from memory. Do 3 Easy + Jump Game II + Partition Labels. |
| Day 7 | Interval day: Non-overlapping Intervals, Min Arrows, Meeting-style problems. Try to break each greedy with a counter-example first. |
| Day 21 | Hard day: Candy, Refueling Stops, IPO. Then list 3 problems where greedy fails and explain the DP alternative. |
