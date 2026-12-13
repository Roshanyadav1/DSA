// #222 Unique Paths (Grid DP)
// Approach: dp[i][j] = dp[i-1][j] + dp[i][j-1], first row/col = 1.
//   Memoization, 2D tabulation, 1D row, and the binomial C(m+n-2, m-1).
// Time: O(m * n)   Space: O(m * n) 2D, O(n) 1D
#include <bits/stdc++.h>
using namespace std;

long long pathsMemo(int i, int j, vector<vector<long long>>& memo) {
    if (i == 0 || j == 0) return 1;                           // straight line along the edge
    long long& res = memo[i][j];
    if (res != -1) return res;
    return res = pathsMemo(i - 1, j, memo) + pathsMemo(i, j - 1, memo); // from top + from left
}

long long pathsTab(int m, int n) {
    vector<vector<long long>> dp(m, vector<long long>(n, 1)); // row 0 and col 0 stay 1
    for (int i = 1; i < m; i++)
        for (int j = 1; j < n; j++) dp[i][j] = dp[i - 1][j] + dp[i][j - 1];
    return dp[m - 1][n - 1];
}

long long pathsRow(int m, int n) {
    vector<long long> row(n, 1);
    for (int i = 1; i < m; i++)
        for (int j = 1; j < n; j++) row[j] += row[j - 1];     // old row[j] = top, row[j-1] = left
    return row[n - 1];
}

long long pathsMath(int m, int n) {
    long long res = 1;
    int k = min(m, n) - 1, N = m + n - 2;
    for (int i = 1; i <= k; i++) res = res * (N - k + i) / i; // stays an exact integer each step
    return res;
}

int main() {
    vector<tuple<int, int, long long>> tests = {{3, 7, 28}, {3, 2, 3}, {1, 1, 1}, {1, 5, 1}, {10, 10, 48620}};
    for (auto& [m, n, expected] : tests) {
        vector<vector<long long>> memo(m, vector<long long>(n, -1));
        cout << m << "x" << n << "  expected " << expected << " vs got memo=" << pathsMemo(m - 1, n - 1, memo)
             << " tab=" << pathsTab(m, n) << " row=" << pathsRow(m, n) << " math=" << pathsMath(m, n) << "\n";
    }
    return 0;
}
