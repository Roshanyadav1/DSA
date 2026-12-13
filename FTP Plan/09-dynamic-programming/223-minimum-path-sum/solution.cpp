// #223 Minimum Path Sum (Grid DP)
// Approach: dp[i][j] = grid[i][j] + min(dp[i-1][j], dp[i][j-1]); first row/col are prefix sums.
//   Memoization, 2D tabulation and 1D rolling row.
// Time: O(m * n)   Space: O(m * n) 2D, O(n) 1D
#include <bits/stdc++.h>
using namespace std;

const int INF = 1e9;

int pathMemo(int i, int j, const vector<vector<int>>& g, vector<vector<int>>& memo) {
    if (i < 0 || j < 0) return INF;                           // outside the grid
    if (i == 0 && j == 0) return g[0][0];
    int& res = memo[i][j];
    if (res != -1) return res;
    return res = g[i][j] + min(pathMemo(i - 1, j, g, memo), pathMemo(i, j - 1, g, memo));
}

int pathTab(const vector<vector<int>>& g) {
    int m = g.size(), n = g[0].size();
    vector<vector<int>> dp(m, vector<int>(n));
    dp[0][0] = g[0][0];
    for (int j = 1; j < n; j++) dp[0][j] = dp[0][j - 1] + g[0][j]; // first row: only from left
    for (int i = 1; i < m; i++) dp[i][0] = dp[i - 1][0] + g[i][0]; // first col: only from top
    for (int i = 1; i < m; i++)
        for (int j = 1; j < n; j++) dp[i][j] = g[i][j] + min(dp[i - 1][j], dp[i][j - 1]);
    return dp[m - 1][n - 1];
}

int pathRow(const vector<vector<int>>& g) {
    int m = g.size(), n = g[0].size();
    vector<int> row(n, INF);
    row[0] = 0;                                               // virtual cell above (0,0)
    for (int i = 0; i < m; i++) {
        row[0] += g[i][0];
        for (int j = 1; j < n; j++) row[j] = g[i][j] + min(row[j], row[j - 1]); // row[j] = top
    }
    return row[n - 1];
}

int main() {
    vector<pair<vector<vector<int>>, int>> tests = {
        {{{1, 3, 1}, {1, 5, 1}, {4, 2, 1}}, 7},
        {{{1, 2, 3}, {4, 5, 6}}, 12},
        {{{5}}, 5},
        {{{1}, {2}, {3}}, 6},
    };
    for (auto& [g, expected] : tests) {
        vector<vector<int>> memo(g.size(), vector<int>(g[0].size(), -1));
        cout << "expected " << expected << " vs got memo=" << pathMemo(g.size() - 1, g[0].size() - 1, g, memo)
             << " tab=" << pathTab(g) << " row=" << pathRow(g) << "\n";
    }
    return 0;
}
