// #62 Word Break problem
// Approach: dp[i] = prefix s[0..i) can be segmented; dp[i] |= dp[j] && s[j..i) in dict, j within maxLen.
// Time: O(n * L^2) with L = longest word   Space: O(n + dict size)
#include <bits/stdc++.h>
using namespace std;

bool wordBreak(const string& s, const vector<string>& wordDict) {
    unordered_set<string> dict(wordDict.begin(), wordDict.end());
    int maxLen = 0;
    for (auto& w : wordDict) maxLen = max(maxLen, (int)w.size());
    int n = (int)s.size();
    vector<bool> dp(n + 1, false);
    dp[0] = true;                                         // empty prefix is always breakable
    for (int i = 1; i <= n; i++) {
        for (int j = i - 1; j >= max(0, i - maxLen); j--) {   // last word is s[j..i), at most maxLen long
            if (dp[j] && dict.count(s.substr(j, i - j))) {
                dp[i] = true;
                break;
            }
        }
    }
    return dp[n];
}

int main() {
    cout << boolalpha;
    vector<tuple<string, vector<string>, bool>> tests = {
        {"leetcode", {"leet", "code"}, true},
        {"applepenapple", {"apple", "pen"}, true},
        {"catsandog", {"cats", "dog", "sand", "and", "cat"}, false},
        {"aaaa", {"a"}, true}};
    for (auto& [s, d, expected] : tests)
        cout << "\"" << s << "\": expected " << expected << " vs got " << wordBreak(s, d) << "\n";
    return 0;
}
