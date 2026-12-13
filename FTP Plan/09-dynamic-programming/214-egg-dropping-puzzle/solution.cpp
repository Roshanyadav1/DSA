// #214 Egg Dropping Puzzle
// Approach: min-max DP.
//   dp[e][f] = 1 + min_x max(dp[e-1][x-1] (breaks), dp[e][f-x] (survives)),
//   dp[e][0] = 0, dp[1][f] = f. Memoization + tabulation O(k*n^2),
//   plus the "floors covered by m moves" DP: cover[e] += cover[e-1] + 1 per move.
// Time: O(k * n^2) classic, O(k * answer) cover   Space: O(k * n), O(k)
#include <bits/stdc++.h>
using namespace std;

int eggMemo(int e, int f, vector<vector<int>>& memo) {
    if (f <= 1 || e == 1) return f;                           // 0/1 floor, or linear scan with 1 egg
    int& res = memo[e][f];
    if (res != -1) return res;
    res = INT_MAX;
    for (int x = 1; x <= f; x++)                              // drop from floor x
        res = min(res, 1 + max(eggMemo(e - 1, x - 1, memo), eggMemo(e, f - x, memo)));
    return res;
}

int eggTab(int k, int n) {
    vector<vector<int>> dp(k + 1, vector<int>(n + 1, 0));
    for (int f = 1; f <= n; f++) dp[1][f] = f;                // one egg: try every floor
    for (int e = 2; e <= k; e++)
        for (int f = 1; f <= n; f++) {
            dp[e][f] = INT_MAX;
            for (int x = 1; x <= f; x++)
                dp[e][f] = min(dp[e][f], 1 + max(dp[e - 1][x - 1], dp[e][f - x]));
        }
    return dp[k][n];
}

int eggMoves(int k, int n) {
    vector<long long> cover(k + 1, 0);                        // cover[e] = floors checkable with m moves
    int m = 0;
    while (cover[k] < n) {
        m++;
        for (int e = k; e >= 1; e--)                          // descending: uses previous move's values
            cover[e] = cover[e] + cover[e - 1] + 1;           // survives-part + breaks-part + this floor
    }
    return m;
}

int main() {
    struct T { int k, n, expected; };
    vector<T> tests = {{2, 10, 4}, {1, 2, 2}, {2, 6, 3}, {3, 14, 4}, {2, 100, 14}, {3, 0, 0}};
    for (auto& t : tests) {
        vector<vector<int>> memo(t.k + 1, vector<int>(t.n + 1, -1));
        cout << "k=" << t.k << " n=" << t.n << "  expected " << t.expected
             << " vs got memo=" << eggMemo(t.k, t.n, memo)
             << " tab=" << eggTab(t.k, t.n)
             << " moves=" << eggMoves(t.k, t.n) << "\n";
    }
    return 0;
}
