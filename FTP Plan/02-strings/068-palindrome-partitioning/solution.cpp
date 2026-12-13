// #68 Palindrome Partitioning
// Approach: precompute isPal[i][j] with DP, then backtrack over the end of the next piece.
// Time: O(n * 2^n)   Space: O(n^2) + O(n) recursion
#include <bits/stdc++.h>
using namespace std;

class Solution {
    vector<vector<bool>> isPal;
    vector<vector<string>> res;
    vector<string> path;

    void backtrack(const string& s, int start) {
        if (start == (int)s.size()) { res.push_back(path); return; }   // used every char: save
        for (int e = start; e < (int)s.size(); e++) {
            if (!isPal[start][e]) continue;
            path.push_back(s.substr(start, e - start + 1));   // choose
            backtrack(s, e + 1);                              // explore the rest
            path.pop_back();                                  // un-choose
        }
    }

public:
    vector<vector<string>> partition(const string& s) {
        int n = (int)s.size();
        isPal.assign(n, vector<bool>(n, false));
        for (int i = n - 1; i >= 0; i--)          // bottom-up so isPal[i+1][j-1] is ready
            for (int j = i; j < n; j++)
                isPal[i][j] = s[i] == s[j] && (j - i < 2 || isPal[i + 1][j - 1]);
        res.clear();
        path.clear();
        backtrack(s, 0);
        return res;
    }
};

string show(const vector<vector<string>>& v) {
    string out = "[";
    for (size_t i = 0; i < v.size(); i++) {
        out += (i ? ", [" : "[");
        for (size_t j = 0; j < v[i].size(); j++) out += (j ? "," : "") + v[i][j];
        out += "]";
    }
    return out + "]";
}

int main() {
    Solution sol;
    vector<pair<string, vector<vector<string>>>> tests = {
        {"aab", {{"a", "a", "b"}, {"aa", "b"}}}, {"a", {{"a"}}}, {"aba", {{"a", "b", "a"}, {"aba"}}}};
    for (auto& [s, expected] : tests)
        cout << "\"" << s << "\": expected " << show(expected) << " vs got " << show(sol.partition(s)) << "\n";
    return 0;
}
