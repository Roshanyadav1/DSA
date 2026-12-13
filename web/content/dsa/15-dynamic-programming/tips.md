---
title: Dynamic Programming – Tips & Tricks
type: tips
---

## Tips & Tricks

1. **Spot it.** There are choices at each step, overlapping sub-problems, and the question asks for the count / min / max / is-it-possible.
2. **The 4 questions.** 1) What does `dp[i]` mean? 2) Transition? 3) Base case? 4) Fill order?
3. **Start with recursion.** Write the brute-force recursion, add a memo, then convert it to a table if you need to.
4. **Write the meaning down.** Put a comment like `// dp[i] = min coins to make amount i` above the array. It prevents most mistakes.
5. **Space optimization.** If `dp[i]` depends only on `dp[i-1]` and `dp[i-2]`, keep two variables instead of an array.
6. **0/1 vs unbounded knapsack.** With a 1D array, 0/1 iterates the capacity **backwards** and unbounded iterates it **forwards**.
7. **Strings → 2D table.** LCS / edit distance: `dp[i][j]` covers the first i chars of A and the first j chars of B. An extra row and column of 0s removes the edge cases.

> 💡 See also: [General problem-solving tips](../../guides/TIPS_AND_TRICKS.md)
