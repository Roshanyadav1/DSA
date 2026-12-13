// #211 Longest Palindromic Subsequence
// Approach: interval DP. dp[i][j] = LPS in s[i..j].
//   s[i]==s[j] -> dp[i+1][j-1] + 2, else max(dp[i+1][j], dp[i][j-1]); dp[i][i] = 1.
//   Fill i from n-1 down, j from i+1 up. Memoization + tabulation.
// Time: O(n^2)   Space: O(n^2)
#include <bits/stdc++.h>
using namespace std;

int lpsMemo(int i, int j, const string& s, vector<vector<int>>& memo) {
    if (i > j) return 0;                                      // empty interval
    if (i == j) return 1;                                     // single char
    int& res = memo[i][j];
    if (res != -1) return res;
    if (s[i] == s[j]) return res = 2 + lpsMemo(i + 1, j - 1, s, memo);
    return res = max(lpsMemo(i + 1, j, s, memo), lpsMemo(i, j - 1, s, memo));
}

int lpsTab(const string& s) {
    int n = s.size();
    vector<vector<int>> dp(n, vector<int>(n, 0));
    for (int i = n - 1; i >= 0; i--) {                        // shorter intervals (larger i) first
        dp[i][i] = 1;
        for (int j = i + 1; j < n; j++) {
            if (s[i] == s[j]) dp[i][j] = (i + 1 <= j - 1 ? dp[i + 1][j - 1] : 0) + 2;
            else dp[i][j] = max(dp[i + 1][j], dp[i][j - 1]);
        }
    }
    return dp[0][n - 1];
}

int main() {
    vector<pair<string, int>> tests = {{"bbbab", 4}, {"cbbd", 2}, {"a", 1}, {"abcde", 1}, {"agbdba", 5}};
    for (auto& [s, expected] : tests) {
        vector<vector<int>> memo(s.size(), vector<int>(s.size(), -1));
        cout << s << "  expected " << expected << " vs got memo="
             << lpsMemo(0, s.size() - 1, s, memo) << " tab=" << lpsTab(s) << "\n";
    }
    return 0;
}
