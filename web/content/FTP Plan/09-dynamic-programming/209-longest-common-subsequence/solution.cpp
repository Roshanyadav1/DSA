// #209 Longest Common Subsequence
// Approach: dp[i][j] = LCS of a[0..i-1], b[0..j-1].
//   match -> dp[i-1][j-1] + 1, else max(dp[i-1][j], dp[i][j-1]); row/col 0 = 0.
//   Memoization + tabulation, plus reconstruction of one LCS string.
// Time: O(n * m)   Space: O(n * m)
#include <bits/stdc++.h>
using namespace std;

int lcsMemo(int i, int j, const string& a, const string& b, vector<vector<int>>& memo) {
    if (i == 0 || j == 0) return 0;                          // an empty prefix
    int& res = memo[i][j];
    if (res != -1) return res;
    if (a[i - 1] == b[j - 1]) return res = 1 + lcsMemo(i - 1, j - 1, a, b, memo);
    return res = max(lcsMemo(i - 1, j, a, b, memo), lcsMemo(i, j - 1, a, b, memo));
}

// Returns {length, one LCS string}
pair<int, string> lcsTab(const string& a, const string& b) {
    int n = a.size(), m = b.size();
    vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++)
            dp[i][j] = (a[i - 1] == b[j - 1]) ? dp[i - 1][j - 1] + 1
                                              : max(dp[i - 1][j], dp[i][j - 1]);
    // Walk back: a diagonal move on a match contributes a character
    string s;
    int i = n, j = m;
    while (i > 0 && j > 0) {
        if (a[i - 1] == b[j - 1]) { s += a[i - 1]; i--; j--; }
        else if (dp[i - 1][j] >= dp[i][j - 1]) i--;
        else j--;
    }
    reverse(s.begin(), s.end());
    return {dp[n][m], s};
}

int main() {
    struct T { string a, b; int expected; };
    vector<T> tests = {{"abcde", "ace", 3}, {"abc", "def", 0}, {"abc", "abc", 3}, {"AGGTAB", "GXTXAYB", 4}};
    for (auto& t : tests) {
        vector<vector<int>> memo(t.a.size() + 1, vector<int>(t.b.size() + 1, -1));
        auto [len, s] = lcsTab(t.a, t.b);
        cout << t.a << " / " << t.b << "  expected " << t.expected
             << " vs got memo=" << lcsMemo(t.a.size(), t.b.size(), t.a, t.b, memo)
             << " tab=" << len << " (\"" << s << "\")\n";
    }
    return 0;
}
