// #67 Shortest Common Supersequence
// Approach: build the LCS table, then backtrack: shared chars written once, others from the side that
//           keeps the larger LCS; flush leftovers and reverse. Length = n + m - LCS.
// Time: O(n * m)   Space: O(n * m)
#include <bits/stdc++.h>
using namespace std;

string shortestCommonSupersequence(const string& a, const string& b) {
    int n = (int)a.size(), m = (int)b.size();
    vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++)
            dp[i][j] = (a[i - 1] == b[j - 1]) ? dp[i - 1][j - 1] + 1 : max(dp[i - 1][j], dp[i][j - 1]);

    string res;                                   // built backwards
    int i = n, j = m;
    while (i > 0 && j > 0) {
        if (a[i - 1] == b[j - 1]) { res += a[i - 1]; i--; j--; }   // shared char: write once
        else if (dp[i - 1][j] >= dp[i][j - 1]) res += a[--i];        // a[i-1] is not in the LCS path
        else res += b[--j];
    }
    while (i > 0) res += a[--i];                  // leftovers of either string
    while (j > 0) res += b[--j];
    reverse(res.begin(), res.end());
    return res;
}

bool isSubsequence(const string& sub, const string& s) {
    size_t k = 0;
    for (char c : s) if (k < sub.size() && sub[k] == c) k++;
    return k == sub.size();
}

int main() {
    // Several SCS may exist, so we print the expected example and also validate length + subsequence property.
    vector<tuple<string, string, string>> tests = {{"abac", "cab", "cabac"}, {"geek", "eke", "gekek"}, {"abc", "def", "defabc"}};
    for (auto& [a, b, expected] : tests) {
        string got = shortestCommonSupersequence(a, b);
        bool valid = got.size() == expected.size() && isSubsequence(a, got) && isSubsequence(b, got);
        cout << a << " + " << b << ": expected \"" << expected << "\" vs got \"" << got << "\""
             << (valid ? "  [valid SCS]" : "  [INVALID]") << "\n";
    }
    return 0;
}
