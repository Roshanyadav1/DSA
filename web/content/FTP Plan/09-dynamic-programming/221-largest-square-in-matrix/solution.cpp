// #221 Largest Square in Matrix (DP on Grid)
// Approach: dp[i][j] = side of largest all-1 square with bottom-right corner (i, j)
//   = 1 + min(top, left, top-left) if mat[i][j] == 1, else 0. Answer = (max side)^2.
//   Memoization + padded tabulation.
// Time: O(m * n)   Space: O(m * n)
#include <bits/stdc++.h>
using namespace std;

int sideMemo(int i, int j, const vector<vector<int>>& mat, vector<vector<int>>& memo) {
    if (i < 0 || j < 0 || mat[i][j] == 0) return 0;           // outside or a 0 cell
    int& res = memo[i][j];
    if (res != -1) return res;
    return res = 1 + min({sideMemo(i - 1, j, mat, memo), sideMemo(i, j - 1, mat, memo),
                          sideMemo(i - 1, j - 1, mat, memo)});
}

int areaMemo(const vector<vector<int>>& mat) {
    int m = mat.size(), n = mat[0].size(), best = 0;
    vector<vector<int>> memo(m, vector<int>(n, -1));
    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++) best = max(best, sideMemo(i, j, mat, memo));
    return best * best;
}

int areaTab(const vector<vector<int>>& mat) {
    int m = mat.size(), n = mat[0].size(), best = 0;
    vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));     // padding row/col of zeros
    for (int i = 1; i <= m; i++)
        for (int j = 1; j <= n; j++)
            if (mat[i - 1][j - 1] == 1) {
                dp[i][j] = 1 + min({dp[i - 1][j], dp[i][j - 1], dp[i - 1][j - 1]}); // weakest neighbour limits
                best = max(best, dp[i][j]);
            }
    return best * best;
}

int main() {
    vector<pair<vector<vector<int>>, int>> tests = {
        {{{1, 0, 1, 0, 0}, {1, 0, 1, 1, 1}, {1, 1, 1, 1, 1}, {1, 0, 0, 1, 0}}, 4},
        {{{0}}, 0},
        {{{0, 1}, {1, 0}}, 1},
        {{{1, 1, 1}, {1, 1, 1}, {1, 1, 1}}, 9},
    };
    for (auto& [mat, expected] : tests)
        cout << "expected " << expected << " vs got memo=" << areaMemo(mat) << " tab=" << areaTab(mat) << "\n";
    return 0;
}
