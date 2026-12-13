// #215 Palindrome Partitioning (minimum cuts)
// Approach: pal[j][i] palindrome table, then cuts[i] = min cuts for s[0..i]:
//   0 if pal[0][i], else min over j>=1 with pal[j][i] of cuts[j-1] + 1.
//   Memoized front-partition recursion + tabulation.
// Time: O(n^2)   Space: O(n^2)
#include <bits/stdc++.h>
using namespace std;

vector<vector<bool>> buildPal(const string& s) {
    int n = s.size();
    vector<vector<bool>> pal(n, vector<bool>(n, false));
    for (int j = n - 1; j >= 0; j--)                          // j descending so pal[j+1][*] is ready
        for (int i = j; i < n; i++)
            pal[j][i] = s[j] == s[i] && (i - j < 2 || pal[j + 1][i - 1]);
    return pal;
}

// f(i) = min number of palindromic pieces for suffix s[i..]
int piecesMemo(int i, const string& s, const vector<vector<bool>>& pal, vector<int>& memo) {
    if (i == (int)s.size()) return 0;
    if (memo[i] != -1) return memo[i];
    int best = INT_MAX;
    for (int j = i; j < (int)s.size(); j++)
        if (pal[i][j]) best = min(best, 1 + piecesMemo(j + 1, s, pal, memo)); // first piece s[i..j]
    return memo[i] = best;
}

int minCutTab(const string& s) {
    int n = s.size();
    auto pal = buildPal(s);
    vector<int> cuts(n, 0);
    for (int i = 0; i < n; i++) {
        if (pal[0][i]) { cuts[i] = 0; continue; }             // whole prefix is a palindrome
        cuts[i] = i;                                          // worst case: cut between every char
        for (int j = 1; j <= i; j++)
            if (pal[j][i]) cuts[i] = min(cuts[i], cuts[j - 1] + 1); // last piece s[j..i]
    }
    return cuts[n - 1];
}

int main() {
    vector<pair<string, int>> tests = {{"aab", 1}, {"ababbbabbababa", 3}, {"a", 0}, {"abc", 2}, {"racecar", 0}};
    for (auto& [s, expected] : tests) {
        auto pal = buildPal(s);
        vector<int> memo(s.size(), -1);
        cout << s << "  expected " << expected << " vs got memo=" << piecesMemo(0, s, pal, memo) - 1
             << " tab=" << minCutTab(s) << "\n";
    }
    return 0;
}
