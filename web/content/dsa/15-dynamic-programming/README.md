---
title: Dynamic Programming
slug: dynamic-programming
order: 15
week: "Week 13-14"
summary: Solve problems with overlapping subproblems by defining a state, writing a transition, and filling answers in the right order so each subproblem is solved exactly once.
---

## What & Why

**Dynamic Programming (DP) = recursion + remembering.** If a problem can be split into smaller
versions of itself (optimal substructure) **and** those smaller versions repeat (overlapping
subproblems), you can solve each subproblem once, store it, and reuse it.

**Analogy:** someone asks you "what is 1+1+1+1+1+1+1+1?" You count: 8. They add "+1" on the
left and ask again. You don't recount — you answer 9 instantly because you *remembered* 8.
That is DP.

Why it matters:

- It turns exponential brute force (`O(2^n)`) into polynomial time (`O(n)`, `O(n^2)`, `O(n*W)`).
- It is the single most asked "hard" topic in FAANG-style interviews.
- Once you learn the **framework** below, most DP problems become "fill in the blanks".

Two signals a problem is DP:

| Signal | Example wording |
|---|---|
| Asks for **count of ways**, **min/max**, **is it possible** | "number of ways", "minimum coins", "longest", "can you reach" |
| Choices at each step whose future depends only on a **small state** | "take or skip", "go right or down", "match or not" |

If it asks to **list all** solutions, it is usually backtracking, not DP.

## Core Concepts

### The 4-step DP framework

Every DP solution answers four questions. Write them down **before** coding.

| Step | Question | Climbing Stairs example |
|---|---|---|
| 1. **State** | What does `dp[i]` (or `dp[i][j]`) *mean* in plain English? | `dp[i]` = number of ways to reach step `i` |
| 2. **Transition** | How is a state built from smaller states? | `dp[i] = dp[i-1] + dp[i-2]` (last move was 1 or 2 steps) |
| 3. **Base case** | Which states are known without recursion? | `dp[0] = 1`, `dp[1] = 1` |
| 4. **Order** | In what order must states be filled so dependencies are ready? | `i` from 2 up to `n` |

Answer = `dp[n]`.

> If you cannot say the state in one English sentence, you are not ready to code.

### The 4 stages of a DP solution (one example: Fibonacci / Climbing Stairs)

`ways(n)` = number of ways to climb `n` stairs taking 1 or 2 steps.

**Stage 1 — Plain recursion (top-down, no memory).** Direct translation of the transition.

```cpp
int ways(int n) {
    if (n <= 1) return 1;                 // base case
    return ways(n - 1) + ways(n - 2);     // transition
}
```

The recursion tree for `n = 5` shows the waste — `ways(3)` is computed twice, `ways(2)` three times:

```
                    ways(5)
               /              \
          ways(4)            ways(3)
         /      \            /     \
     ways(3)  ways(2)    ways(2)  ways(1)
     /    \    /   \      /   \
 ways(2) w(1) w(1) w(0) w(1) w(0)
  /   \
w(1) w(0)
```

Time `O(2^n)`, space `O(n)` (call stack).

**Stage 2 — Memoization (top-down + cache).** Same recursion, but store each answer the first
time and return it on repeat calls.

```cpp
int ways(int n, vector<int>& memo) {
    if (n <= 1) return 1;
    if (memo[n] != -1) return memo[n];             // already solved
    return memo[n] = ways(n - 1, memo) + ways(n - 2, memo);
}
// call: vector<int> memo(n + 1, -1); ways(n, memo);
```

Each state `0..n` is computed once → time `O(n)`, space `O(n)` memo + `O(n)` stack.

**Stage 3 — Tabulation (bottom-up).** Remove recursion: fill a table from the base cases upward
in the **order** from step 4 of the framework.

```cpp
int ways(int n) {
    vector<int> dp(n + 1);
    dp[0] = 1; if (n >= 1) dp[1] = 1;
    for (int i = 2; i <= n; i++) dp[i] = dp[i - 1] + dp[i - 2];
    return dp[n];
}
```

| i | 0 | 1 | 2 | 3 | 4 | 5 |
|---|---|---|---|---|---|---|
| dp[i] | 1 | 1 | 2 | 3 | 5 | 8 |

Time `O(n)`, space `O(n)`, no stack-overflow risk.

**Stage 4 — Space optimisation.** `dp[i]` only looks at the previous **two** cells, so keep two variables.

```cpp
int ways(int n) {
    int prev2 = 1, prev1 = 1;           // dp[i-2], dp[i-1]
    for (int i = 2; i <= n; i++) {
        int cur = prev1 + prev2;
        prev2 = prev1; prev1 = cur;
    }
    return prev1;
}
```

Time `O(n)`, space `O(1)`.

**Rule of thumb:** in interviews, write memoization first (it mirrors your thinking), then convert
to tabulation, then mention/perform the space optimisation.

### Top-down vs bottom-up

| | Memoization (top-down) | Tabulation (bottom-up) |
|---|---|---|
| Thinking | Natural — just recursion | Must figure out fill order |
| States computed | Only reachable ones | All states |
| Overhead | Function calls, stack depth | Tight loops, cache-friendly |
| Risk | Stack overflow for n ≈ 1e5+ | None |
| Space optimisation | Hard | Easy (rolling arrays) |

### Terminology

- **Optimal substructure** — optimal answer is built from optimal answers of subproblems.
- **Overlapping subproblems** — the same subproblem appears many times in the recursion tree.
- **State space** — all possible values of the state; time ≈ `#states × cost per transition`.
- **Rolling array** — keep only the last row/rows of a 2D table.

## Operations & Complexity

| DP family | Typical state | Time | Space | Notes |
|---|---|---|---|---|
| 1D linear | `dp[i]` | O(n) | O(n) → O(1) | Climbing stairs, house robber |
| 2D grid | `dp[r][c]` | O(m·n) | O(m·n) → O(n) | Unique paths, min path sum |
| 0/1 knapsack | `dp[i][w]` | O(n·W) | O(n·W) → O(W) | Iterate `w` **downwards** in 1D |
| Unbounded knapsack | `dp[w]` | O(n·W) | O(W) | Iterate `w` **upwards** (coin change) |
| LCS / edit distance | `dp[i][j]` over two strings | O(n·m) | O(n·m) → O(m) | Match/mismatch transitions |
| LIS | `dp[i]` or tails array | O(n²) / O(n log n) | O(n) | Binary search on tails |
| Interval | `dp[l][r]` | O(n³) | O(n²) | Fill by increasing length |
| DP on trees | `dp[node][k]` via DFS | O(n) | O(n) | Children before parent (post-order) |
| Bitmask | `dp[mask][i]` | O(2ⁿ·n²) | O(2ⁿ·n) | n ≤ ~20 |

General formula: **time = number of states × work per state.**

## Patterns & Templates

### 1. 1D DP (linear sequence)

**When:** answer at position `i` depends on a few earlier positions. "Take or skip element i".

```cpp
// dp[i] = best answer considering first i elements
int solve1D(const vector<int>& a) {
    int n = a.size();
    vector<int> dp(n + 1, 0);
    dp[0] = 0;                                   // base: empty prefix
    for (int i = 1; i <= n; i++) {
        dp[i] = dp[i - 1];                       // skip a[i-1]
        if (i >= 2) dp[i] = max(dp[i], dp[i - 2] + a[i - 1]); // take a[i-1]
        else        dp[i] = max(dp[i], a[i - 1]);
    }
    return dp[n];
}
```

**Worked example (House Robber)** `a = [2, 7, 9, 3, 1]` → `dp = [0, 2, 7, 11, 11, 12]`, answer `12`.

### 2. 2D grid DP

**When:** move on a grid only right/down (no cycles), count paths or min cost.

```cpp
// dp[r][c] = min cost to reach (r, c) from (0, 0)
int minPathSum(vector<vector<int>>& g) {
    int m = g.size(), n = g[0].size();
    vector<vector<int>> dp(m, vector<int>(n, 0));
    for (int r = 0; r < m; r++)
        for (int c = 0; c < n; c++) {
            if (r == 0 && c == 0) dp[r][c] = g[0][0];
            else if (r == 0) dp[r][c] = dp[r][c - 1] + g[r][c];
            else if (c == 0) dp[r][c] = dp[r - 1][c] + g[r][c];
            else dp[r][c] = min(dp[r - 1][c], dp[r][c - 1]) + g[r][c];
        }
    return dp[m - 1][n - 1];
}
```

**Worked example:** grid `[[1,3,1],[1,5,1],[4,2,1]]`

| | c0 | c1 | c2 |
|---|---|---|---|
| r0 | 1 | 4 | 5 |
| r1 | 2 | 7 | 6 |
| r2 | 6 | 8 | **7** |

### 3. Knapsack (0/1 and unbounded)

**When:** pick items with weight/cost to hit or stay under a capacity; each item used once (0/1)
or unlimited times (unbounded).

```cpp
// 0/1 knapsack, 1D: iterate capacity DOWNWARD so each item is used at most once
int knapsack01(vector<int>& wt, vector<int>& val, int W) {
    vector<int> dp(W + 1, 0);                 // dp[w] = best value with capacity w
    for (int i = 0; i < (int)wt.size(); i++)
        for (int w = W; w >= wt[i]; w--)
            dp[w] = max(dp[w], dp[w - wt[i]] + val[i]);
    return dp[W];
}

// Unbounded (coin change): iterate capacity UPWARD so an item can be reused
int coinChange(vector<int>& coins, int amount) {
    const int INF = 1e9;
    vector<int> dp(amount + 1, INF); dp[0] = 0;
    for (int c : coins)
        for (int a = c; a <= amount; a++)
            dp[a] = min(dp[a], dp[a - c] + 1);
    return dp[amount] >= INF ? -1 : dp[amount];
}
```

**Worked example:** `wt=[1,3,4], val=[15,20,30], W=4` → take items 0 and 1 (wt 4, val 35)
vs item 2 alone (30) → answer `35`.

Variants: subset sum, partition equal subset sum, target sum, coin change II (count ways).

### 4. LCS / two-string DP

**When:** two sequences, compare prefixes. "Longest common", "edit distance", "is subsequence",
"distinct subsequences".

```cpp
// dp[i][j] = answer for a[0..i-1] and b[0..j-1]
int lcs(const string& a, const string& b) {
    int n = a.size(), m = b.size();
    vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0)); // row/col 0 = empty string
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++)
            dp[i][j] = (a[i - 1] == b[j - 1]) ? dp[i - 1][j - 1] + 1
                                              : max(dp[i - 1][j], dp[i][j - 1]);
    return dp[n][m];
}
```

**Worked example:** `lcs("abcde", "ace") = 3` ("ace").
Edit distance uses the same table with `min(insert, delete, replace) + 1` on mismatch.

### 5. LIS (longest increasing subsequence)

**When:** "longest chain / increasing / envelopes / non-decreasing".

```cpp
// O(n^2): dp[i] = length of LIS ending exactly at i
int lisN2(vector<int>& a) {
    int n = a.size(), best = 0;
    vector<int> dp(n, 1);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < i; j++) if (a[j] < a[i]) dp[i] = max(dp[i], dp[j] + 1);
        best = max(best, dp[i]);
    }
    return best;
}

// O(n log n): tails[k] = smallest tail of an increasing subsequence of length k+1
int lisFast(vector<int>& a) {
    vector<int> tails;
    for (int x : a) {
        auto it = lower_bound(tails.begin(), tails.end(), x);
        if (it == tails.end()) tails.push_back(x); else *it = x;
    }
    return tails.size();
}
```

**Worked example:** `[10,9,2,5,3,7,101,18]` → `4` (e.g. `2,3,7,18`).

### 6. Interval DP

**When:** answer for a range `[l, r]` depends on splitting it at some `k`. "Burst balloons",
"matrix chain multiplication", "palindrome partitioning", "minimum cost to cut a stick".

```cpp
// dp[l][r] = best answer for subarray l..r; fill by increasing LENGTH
int intervalDP(int n /*, cost data */) {
    vector<vector<int>> dp(n, vector<int>(n, 0));
    for (int len = 2; len <= n; len++)
        for (int l = 0; l + len - 1 < n; l++) {
            int r = l + len - 1;
            dp[l][r] = INT_MAX;
            for (int k = l; k < r; k++)
                dp[l][r] = min(dp[l][r], dp[l][k] + dp[k + 1][r] /* + cost(l, k, r) */);
        }
    return dp[0][n - 1];
}
```

**Worked example (longest palindromic subsequence, a cousin):** `"bbbab"` → `4` ("bbbb");
`dp[l][r] = s[l]==s[r] ? dp[l+1][r-1]+2 : max(dp[l+1][r], dp[l][r-1])`.

### 7. DP on trees

**When:** a tree where each node's answer depends on its children. Use post-order DFS and return
a small tuple per node.

```cpp
// House Robber III: return {best if node robbed, best if node not robbed}
pair<int,int> dfs(TreeNode* node) {
    if (!node) return {0, 0};
    auto [lRob, lSkip] = dfs(node->left);
    auto [rRob, rSkip] = dfs(node->right);
    int rob  = node->val + lSkip + rSkip;               // can't rob children
    int skip = max(lRob, lSkip) + max(rRob, rSkip);     // children free to choose
    return {rob, skip};
}
// answer = max(dfs(root).first, dfs(root).second)
```

**Worked example:** tree `[3,2,3,null,3,null,1]` → rob `3 + 3 + 1 = 7`.
Same shape solves diameter of tree, max path sum, binary tree cameras.

### How to attack a new DP problem (checklist)

1. Write brute-force recursion with the choices at each step.
2. Identify the parameters that change → that is your **state**.
3. Add a memo keyed by the state → memoization.
4. Reverse the dependency direction → tabulation; pick the fill **order**.
5. Look at which previous rows/cells are used → space optimise.

## Common Pitfalls

- **Vague state.** "dp[i] = answer" is not a state. Say "dp[i] = max money robbing houses 0..i-1".
- **Off-by-one in table size.** Using `dp[n]` but allocating `n` cells. Prefer size `n+1` with index 0 = empty prefix.
- **Wrong loop direction in 1D knapsack.** 0/1 → capacity goes **down**; unbounded → **up**.
- **Memo sentinel collides with a real answer.** If 0 or -1 can be valid answers, use a separate `visited` array or `INT_MIN`.
- **Integer overflow** when counting ways — use `long long` or mod `1e9+7`.
- **Using `INT_MAX` then adding 1** → overflow. Use a safe `INF = 1e9`.
- **Greedy instead of DP.** Coin change with coins `[1,3,4]`, amount 6: greedy gives 4+1+1 (3 coins), DP gives 3+3 (2 coins).
- **Forgetting the order** in interval DP — must fill by length, not by `l` then `r`.
- **Deep recursion** in memoization for n ≈ 1e5 → stack overflow; switch to tabulation.

## Problems in this Topic

- [01 – Climbing Stairs](./problems/01-climbing-stairs/) — Fibonacci in disguise; the canonical recursion → memo → table → O(1) walk-through.
- [02 – House Robber](./problems/02-house-robber/) — 1D "take or skip" with `dp[i] = max(dp[i-1], dp[i-2] + a[i])`.
- [03 – Coin Change](./problems/03-coin-change/) — unbounded knapsack; min coins with `dp[a] = min(dp[a - c] + 1)`.
- [04 – Longest Common Subsequence](./problems/04-longest-common-subsequence/) — the classic two-string 2D table.
- [05 – 0/1 Knapsack](./problems/05-zero-one-knapsack/) — take/skip with capacity; 2D → 1D with reverse loop.
- [06 – Longest Increasing Subsequence](./problems/06-longest-increasing-subsequence/) — O(n²) DP and O(n log n) patience sorting.

## Checklist

- [ ] I can define state, transition, base case and order for a DP problem before coding.
- [ ] I can convert a recursive solution into memoization by adding a cache.
- [ ] I can convert memoization into tabulation and choose the correct fill order.
- [ ] I can reduce a 2D table to 1D (rolling array) and explain why the loop direction matters.
- [ ] I can recognise 1D, grid, knapsack, LCS, LIS, interval and tree DP from the problem wording.
- [ ] I can solve 0/1 knapsack and unbounded knapsack and explain the difference.
- [ ] I can fill an LCS table by hand and reconstruct the subsequence.
- [ ] I can solve LIS in O(n log n) and explain why `tails` stays sorted.
- [ ] I can state time complexity as (#states × work per state).
- [ ] I can explain when greedy fails and DP is required.
