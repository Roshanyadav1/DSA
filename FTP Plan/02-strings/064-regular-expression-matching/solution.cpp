// #64 Regular Expression Matching
// Approach: dp[i][j] = s[0..i) matches p[0..j). For "x*": zero copies (dp[i][j-2]) or one more
//           copy if s[i-1] matches x (dp[i-1][j]). Otherwise a single-char match.
// Time: O(n * m)   Space: O(n * m)
#include <bits/stdc++.h>
using namespace std;

bool isMatch(const string& s, const string& p) {
    int n = (int)s.size(), m = (int)p.size();
    auto match = [](char c, char x) { return x == '.' || x == c; };
    vector<vector<bool>> dp(n + 1, vector<bool>(m + 1, false));
    dp[0][0] = true;
    for (int j = 2; j <= m; j++)                        // empty s matches patterns like a*b*
        if (p[j - 1] == '*') dp[0][j] = dp[0][j - 2];
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (p[j - 1] == '*') {
                // j >= 2 is guaranteed: every '*' has a preceding character
                dp[i][j] = dp[i][j - 2]                                  // use "x*" zero times
                           || (match(s[i - 1], p[j - 2]) && dp[i - 1][j]); // consume one more s char
            } else {
                dp[i][j] = match(s[i - 1], p[j - 1]) && dp[i - 1][j - 1];
            }
        }
    }
    return dp[n][m];
}

int main() {
    cout << boolalpha;
    vector<tuple<string, string, bool>> tests = {
        {"aa", "a", false}, {"aa", "a*", true}, {"ab", ".*", true}, {"aab", "c*a*b", true}, {"mississippi", "mis*is*p*.", false}};
    for (auto& [s, p, expected] : tests)
        cout << "s=\"" << s << "\", p=\"" << p << "\": expected " << expected << " vs got " << isMatch(s, p) << "\n";
    return 0;
}
