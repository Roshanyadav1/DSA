// #65 Wildcard Matching
// Approach: dp[i][j] = s[0..i) matches p[0..j). '*' -> dp[i][j-1] (empty) or dp[i-1][j] (eat one char);
//           '?' or equal char -> dp[i-1][j-1].
// Time: O(n * m)   Space: O(n * m)
#include <bits/stdc++.h>
using namespace std;

bool isMatch(const string& s, const string& p) {
    int n = (int)s.size(), m = (int)p.size();
    vector<vector<bool>> dp(n + 1, vector<bool>(m + 1, false));
    dp[0][0] = true;
    for (int j = 1; j <= m; j++) dp[0][j] = dp[0][j - 1] && p[j - 1] == '*';   // only leading stars match ""
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (p[j - 1] == '*')
                dp[i][j] = dp[i][j - 1] || dp[i - 1][j];   // star matches empty OR absorbs s[i-1]
            else if (p[j - 1] == '?' || p[j - 1] == s[i - 1])
                dp[i][j] = dp[i - 1][j - 1];
        }
    }
    return dp[n][m];
}

int main() {
    cout << boolalpha;
    vector<tuple<string, string, bool>> tests = {
        {"aa", "a", false}, {"aa", "*", true}, {"cb", "?a", false}, {"adceb", "*a*b", true}, {"acdcb", "a*c?b", false}, {"", "***", true}};
    for (auto& [s, p, expected] : tests)
        cout << "s=\"" << s << "\", p=\"" << p << "\": expected " << expected << " vs got " << isMatch(s, p) << "\n";
    return 0;
}
