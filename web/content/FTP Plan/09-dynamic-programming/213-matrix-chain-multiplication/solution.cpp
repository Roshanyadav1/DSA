// #213 Matrix Chain Multiplication
// Approach: interval DP over the chain A_i..A_j (A_i is p[i-1] x p[i]).
//   dp[i][j] = min_k dp[i][k] + dp[k+1][j] + p[i-1]*p[k]*p[j], dp[i][i] = 0.
//   Fill by chain length. Memoization + tabulation; also prints the parenthesisation.
// Time: O(n^3)   Space: O(n^2)
#include <bits/stdc++.h>
using namespace std;

long long mcmMemo(int i, int j, const vector<int>& p, vector<vector<long long>>& memo) {
    if (i == j) return 0;                                     // single matrix
    long long& res = memo[i][j];
    if (res != -1) return res;
    res = LLONG_MAX;
    for (int k = i; k < j; k++)                               // last multiplication splits at k
        res = min(res, mcmMemo(i, k, p, memo) + mcmMemo(k + 1, j, p, memo) + 1LL * p[i - 1] * p[k] * p[j]);
    return res;
}

string build(int i, int j, const vector<vector<int>>& split) {
    if (i == j) return "A" + to_string(i);
    int k = split[i][j];
    return "(" + build(i, k, split) + "*" + build(k + 1, j, split) + ")";
}

pair<long long, string> mcmTab(const vector<int>& p) {
    int n = p.size() - 1;                                     // number of matrices
    vector<vector<long long>> dp(n + 1, vector<long long>(n + 1, 0));
    vector<vector<int>> split(n + 1, vector<int>(n + 1, 0));
    for (int len = 2; len <= n; len++)                        // shorter chains first
        for (int i = 1; i + len - 1 <= n; i++) {
            int j = i + len - 1;
            dp[i][j] = LLONG_MAX;
            for (int k = i; k < j; k++) {
                long long cost = dp[i][k] + dp[k + 1][j] + 1LL * p[i - 1] * p[k] * p[j];
                if (cost < dp[i][j]) { dp[i][j] = cost; split[i][j] = k; }
            }
        }
    return {dp[1][n], build(1, n, split)};
}

int main() {
    vector<pair<vector<int>, long long>> tests = {
        {{1, 2, 3, 4, 3}, 30}, {{10, 20, 30}, 6000}, {{40, 20, 30, 10, 30}, 26000}, {{5, 7}, 0},
    };
    for (auto& [p, expected] : tests) {
        int n = p.size() - 1;
        vector<vector<long long>> memo(n + 1, vector<long long>(n + 1, -1));
        auto [cost, order] = mcmTab(p);
        cout << "expected " << expected << " vs got memo=" << mcmMemo(1, n, p, memo)
             << " tab=" << cost << "  " << order << "\n";
    }
    return 0;
}
