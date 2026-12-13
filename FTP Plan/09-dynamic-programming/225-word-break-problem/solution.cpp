// #225 Word Break Problem (DP)
// Approach: dp[i] = prefix s[0..i) is segmentable; dp[0] = true;
//   dp[i] = OR over j of dp[j] && s[j..i) in dict (length capped at the longest word).
//   Memoization (suffix form) + tabulation.
// Time: O(n * L * L) with cap L = longest word   Space: O(n + dict)
#include <bits/stdc++.h>
using namespace std;

// f(start): can s[start..] be segmented? memo: -1 unknown, 0 no, 1 yes
bool breakMemo(int start, const string& s, const unordered_set<string>& dict, int maxLen, vector<int>& memo) {
    if (start == (int)s.size()) return true;
    if (memo[start] != -1) return memo[start];
    for (int len = 1; len <= maxLen && start + len <= (int)s.size(); len++)
        if (dict.count(s.substr(start, len)) && breakMemo(start + len, s, dict, maxLen, memo))
            return memo[start] = 1;                           // first word s[start..start+len)
    return memo[start] = 0;
}

bool breakTab(const string& s, const unordered_set<string>& dict, int maxLen) {
    int n = s.size();
    vector<bool> dp(n + 1, false);
    dp[0] = true;                                             // empty prefix
    for (int i = 1; i <= n; i++)
        for (int j = i - 1; j >= max(0, i - maxLen); j--)     // last word s[j..i)
            if (dp[j] && dict.count(s.substr(j, i - j))) { dp[i] = true; break; }
    return dp[n];
}

int main() {
    struct T { string s; vector<string> words; bool expected; };
    vector<T> tests = {
        {"leetcode", {"leet", "code"}, true},
        {"catsandog", {"cats", "dog", "sand", "and", "cat"}, false},
        {"applepenapple", {"apple", "pen"}, true},
        {"aaaaaaab", {"a", "aa", "aaa"}, false},
    };
    cout << boolalpha;
    for (auto& t : tests) {
        unordered_set<string> dict(t.words.begin(), t.words.end());
        int maxLen = 0;
        for (auto& w : t.words) maxLen = max(maxLen, (int)w.size());
        vector<int> memo(t.s.size(), -1);
        cout << t.s << "  expected " << t.expected << " vs got memo=" << breakMemo(0, t.s, dict, maxLen, memo)
             << " tab=" << breakTab(t.s, dict, maxLen) << "\n";
    }
    return 0;
}
