// #115 Print all permutations of a string
// Approach: sort, then backtrack with used[]; skip a duplicate char unless its equal left twin is used.
// Time: O(n * n!)   Space: O(n) recursion (excluding output)
#include <bits/stdc++.h>
using namespace std;

void dfs(const string& s, vector<bool>& used, string& path, vector<string>& out) {
    if (path.size() == s.size()) {
        out.push_back(path);
        return;
    }
    for (int i = 0; i < (int)s.size(); i++) {
        if (used[i]) continue;
        // equal chars must be taken left-to-right, otherwise we'd produce duplicates
        if (i > 0 && s[i] == s[i - 1] && !used[i - 1]) continue;
        used[i] = true;
        path.push_back(s[i]);
        dfs(s, used, path, out);
        path.pop_back();                    // un-choose
        used[i] = false;
    }
}

vector<string> permutations(string s) {
    sort(s.begin(), s.end());               // lexicographic order + groups duplicates
    vector<bool> used(s.size(), false);
    vector<string> out;
    string path;
    dfs(s, used, path, out);
    return out;
}

string join(const vector<string>& v) {
    string r;
    for (size_t i = 0; i < v.size(); i++) r += (i ? " " : "") + v[i];
    return r;
}

int main() {
    vector<pair<string, string>> tests = {
        {"ABC", "ABC ACB BAC BCA CAB CBA"},
        {"AAB", "AAB ABA BAA"},
        {"Z", "Z"},
    };
    for (auto& [s, expected] : tests) {
        cout << "s = " << s << "\n  expected: " << expected << "\n  got:      " << join(permutations(s)) << "\n";
    }
    return 0;
}
