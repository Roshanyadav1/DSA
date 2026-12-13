// #66 Longest Common Subsequence
// Approach: dp[i][j] = LCS of prefixes; match -> diagonal + 1, else max(up, left). Backtrack for the string.
// Time: O(n * m)   Space: O(n * m)
#include <bits/stdc++.h>
using namespace std;

pair<int, string> lcs(const string& a, const string& b) {
    int n = (int)a.size(), m = (int)b.size();
    vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));   // row/col 0 = empty prefix
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++)
            dp[i][j] = (a[i - 1] == b[j - 1]) ? dp[i - 1][j - 1] + 1 : max(dp[i - 1][j], dp[i][j - 1]);

    string seq;                                              // rebuild one LCS from (n, m)
    int i = n, j = m;
    while (i > 0 && j > 0) {
        if (a[i - 1] == b[j - 1]) { seq += a[i - 1]; i--; j--; }
        else if (dp[i - 1][j] >= dp[i][j - 1]) i--;          // move toward the larger neighbor
        else j--;
    }
    reverse(seq.begin(), seq.end());
    return {dp[n][m], seq};
}

int main() {
    vector<tuple<string, string, int>> tests = {{"abcde", "ace", 3}, {"abc", "abc", 3}, {"abc", "def", 0}, {"aaaa", "aa", 2}};
    for (auto& [a, b, expected] : tests) {
        auto [len, seq] = lcs(a, b);
        cout << a << " / " << b << ": expected " << expected << " vs got " << len << " (\"" << seq << "\")\n";
    }
    return 0;
}
