/*
 * Problem : Longest Common Subsequence (LeetCode 1143)
 * Approach: 2D DP over prefixes.
 *           dp[i][j] = LCS of text1[0..i-1] and text2[0..j-1]
 *           match    -> dp[i-1][j-1] + 1
 *           mismatch -> max(dp[i-1][j], dp[i][j-1])
 *           Versions: memoization, tabulation (+ reconstruction), two-row optimised.
 * Time    : O(n * m)
 * Space   : O(n * m) memo / tabulation, O(m) optimised
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    // ---------- Memoization (top-down) ----------
    int lcsMemo(const string& a, const string& b) {
        vector<vector<int>> memo(a.size() + 1, vector<int>(b.size() + 1, -1));
        return helper(a, b, a.size(), b.size(), memo);
    }

    // ---------- Tabulation (bottom-up) ----------
    int longestCommonSubsequence(const string& text1, const string& text2) {
        int n = text1.size(), m = text2.size();
        vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0)); // row 0 / col 0 = empty prefix
        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= m; j++)
                dp[i][j] = (text1[i - 1] == text2[j - 1])
                               ? dp[i - 1][j - 1] + 1                 // extend diagonal
                               : max(dp[i - 1][j], dp[i][j - 1]);     // drop one char
        return dp[n][m];
    }

    // ---------- Two-row space optimisation ----------
    int lcsOptimised(const string& a, const string& b) {
        int m = b.size();
        vector<int> prev(m + 1, 0), cur(m + 1, 0);    // prev = row i-1, cur = row i
        for (char ca : a) {
            for (int j = 1; j <= m; j++)
                cur[j] = (ca == b[j - 1]) ? prev[j - 1] + 1 : max(prev[j], cur[j - 1]);
            swap(prev, cur);                          // current row becomes previous
        }
        return prev[m];
    }

    // ---------- Reconstruct one LCS string from the full table ----------
    string lcsString(const string& a, const string& b) {
        int n = a.size(), m = b.size();
        vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));
        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= m; j++)
                dp[i][j] = (a[i - 1] == b[j - 1]) ? dp[i - 1][j - 1] + 1
                                                  : max(dp[i - 1][j], dp[i][j - 1]);
        string res;
        int i = n, j = m;
        while (i > 0 && j > 0) {
            if (a[i - 1] == b[j - 1]) { res += a[i - 1]; i--; j--; } // char is in LCS
            else if (dp[i - 1][j] >= dp[i][j - 1]) i--;               // came from above
            else j--;                                                  // came from left
        }
        reverse(res.begin(), res.end());              // collected backwards
        return res;
    }

private:
    int helper(const string& a, const string& b, int i, int j, vector<vector<int>>& memo) {
        if (i == 0 || j == 0) return 0;               // an empty prefix shares nothing
        if (memo[i][j] != -1) return memo[i][j];
        if (a[i - 1] == b[j - 1])
            return memo[i][j] = 1 + helper(a, b, i - 1, j - 1, memo);
        return memo[i][j] = max(helper(a, b, i - 1, j, memo), helper(a, b, i, j - 1, memo));
    }
};

int main() {
    Solution s;
    struct Test { string a, b; int expected; };
    vector<Test> tests = {
        {"abcde", "ace", 3},
        {"abc", "abc", 3},
        {"abc", "def", 0},
        {"AGGTAB", "GXTXAYB", 4},
    };
    for (auto& t : tests) {
        cout << "\"" << t.a << "\" vs \"" << t.b << "\""
             << " | memo: " << s.lcsMemo(t.a, t.b)
             << " | tabulation: " << s.longestCommonSubsequence(t.a, t.b)
             << " | two-row: " << s.lcsOptimised(t.a, t.b)
             << " | lcs: \"" << s.lcsString(t.a, t.b) << "\""
             << " | expected: " << t.expected << "\n";
    }
    return 0;
}
