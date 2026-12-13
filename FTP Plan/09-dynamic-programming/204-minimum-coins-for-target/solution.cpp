// #204 Minimum Coins for Target
// Approach: unbounded knapsack with min.
//   dp[t] = min over coins c <= t of dp[t-c] + 1, dp[0] = 0, INF = target + 1.
//   Memoization + tabulation.
// Time: O(target * n)   Space: O(target)
#include <bits/stdc++.h>
using namespace std;

int minMemo(int t, const vector<int>& coins, vector<int>& memo, int INF) {
    if (t == 0) return 0;
    if (memo[t] != -1) return memo[t];
    int best = INF;
    for (int c : coins)
        if (c <= t) best = min(best, minMemo(t - c, coins, memo, INF) + 1); // c is the last coin
    return memo[t] = min(best, INF);                       // clamp so INF stays INF
}

int minTab(const vector<int>& coins, int target) {
    const int INF = target + 1;                            // more coins than could ever be needed
    vector<int> dp(target + 1, INF);
    dp[0] = 0;
    for (int t = 1; t <= target; t++)
        for (int c : coins)
            if (c <= t) dp[t] = min(dp[t], dp[t - c] + 1);
    return dp[target] >= INF ? -1 : dp[target];
}

int main() {
    struct T { vector<int> coins; int target; int expected; };
    vector<T> tests = {{{1, 2, 5}, 11, 3}, {{2}, 3, -1}, {{1}, 0, 0}, {{1, 3, 4}, 6, 2}};
    for (auto& t : tests) {
        int INF = t.target + 1;
        vector<int> memo(t.target + 1, -1);
        int m = minMemo(t.target, t.coins, memo, INF);
        cout << "target=" << t.target << "  expected " << t.expected
             << " vs got memo=" << (m >= INF ? -1 : m)
             << " tab=" << minTab(t.coins, t.target) << "\n";
    }
    return 0;
}
