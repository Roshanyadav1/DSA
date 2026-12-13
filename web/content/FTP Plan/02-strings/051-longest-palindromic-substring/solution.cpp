// #51 Longest Palindromic Substring
// Approach: expand around each of the 2n-1 centers (odd: i,i  even: i,i+1); keep the widest.
// Time: O(n^2)   Space: O(1)
#include <bits/stdc++.h>
using namespace std;

string longestPalindrome(const string& s) {
    int n = (int)s.size(), bestStart = 0, bestLen = n ? 1 : 0;
    auto expand = [&](int l, int r) {
        while (l >= 0 && r < n && s[l] == s[r]) { l--; r++; }
        int len = r - l - 1;                  // loop overshot by one on each side
        if (len > bestLen) { bestLen = len; bestStart = l + 1; }
    };
    for (int i = 0; i < n; i++) {
        expand(i, i);       // odd-length palindromes centered at i
        expand(i, i + 1);   // even-length palindromes centered between i and i+1
    }
    return s.substr(bestStart, bestLen);
}

int main() {
    vector<pair<string, string>> tests = {{"babad", "bab"}, {"cbbd", "bb"}, {"a", "a"}, {"aaaa", "aaaa"}, {"forgeeksskeegfor", "geeksskeeg"}};
    for (auto& [s, expected] : tests)
        cout << "\"" << s << "\": expected \"" << expected << "\" vs got \"" << longestPalindrome(s) << "\"\n";
    return 0;
}
