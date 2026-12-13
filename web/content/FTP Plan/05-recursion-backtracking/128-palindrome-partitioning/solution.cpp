// #128 Palindrome partitioning (backtracking)
// Approach: precompute isPal[i][j] with DP, then backtrack: choose a palindromic prefix, recurse on the rest.
// Time: O(n * 2^n)   Space: O(n^2) table + O(n) recursion (excluding output)
#include <bits/stdc++.h>
using namespace std;

class PalPartition {
    string s;
    vector<vector<bool>> isPal;
    vector<string> path;
    vector<vector<string>> res;

    void dfs(int start) {
        int n = s.size();
        if (start == n) {                       // whole string consumed
            res.push_back(path);
            return;
        }
        for (int end = start; end < n; end++) {
            if (!isPal[start][end]) continue;   // prune non-palindromic pieces
            path.push_back(s.substr(start, end - start + 1));
            dfs(end + 1);
            path.pop_back();
        }
    }

public:
    vector<vector<string>> partition(const string& str) {
        s = str;
        int n = s.size();
        isPal.assign(n, vector<bool>(n, false));
        for (int i = n - 1; i >= 0; i--)        // i downward so isPal[i+1][j-1] is ready
            for (int j = i; j < n; j++)
                isPal[i][j] = s[i] == s[j] && (j - i < 2 || isPal[i + 1][j - 1]);
        res.clear();
        path.clear();
        dfs(0);
        return res;
    }
};

string show(const vector<vector<string>>& v) {
    string r = "[";
    for (size_t i = 0; i < v.size(); i++) {
        r += i ? ", [" : "[";
        for (size_t j = 0; j < v[i].size(); j++) r += (j ? ",\"" : "\"") + v[i][j] + "\"";
        r += "]";
    }
    return r + "]";
}

int main() {
    PalPartition p;
    cout << "s = aab: expected [[\"a\",\"a\",\"b\"], [\"aa\",\"b\"]]\n         got      " << show(p.partition("aab")) << "\n";
    cout << "s = a:   expected [[\"a\"]]\n         got      " << show(p.partition("a")) << "\n";
    cout << "s = aaaa count: expected 8 vs got " << p.partition("aaaa").size() << "\n";
    return 0;
}
