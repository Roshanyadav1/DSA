// #60 Z-Algorithm / KMP Pattern Searching
// Approach: KMP with the lps (longest proper prefix = suffix) array; Z-algorithm shown as a cross-check.
// Time: O(n + m)   Space: O(m) for KMP, O(n + m) for Z
#include <bits/stdc++.h>
using namespace std;

vector<int> buildLps(const string& pat) {
    int m = (int)pat.size();
    vector<int> lps(m, 0);
    int len = 0;                                     // length of current matched prefix
    for (int i = 1; i < m; i++) {
        while (len > 0 && pat[i] != pat[len]) len = lps[len - 1];   // fall back to shorter border
        if (pat[i] == pat[len]) len++;
        lps[i] = len;
    }
    return lps;
}

vector<int> kmpSearch(const string& txt, const string& pat) {
    vector<int> res;
    int n = (int)txt.size(), m = (int)pat.size();
    if (m == 0 || m > n) return res;
    vector<int> lps = buildLps(pat);
    int j = 0;                                       // chars of pat matched so far
    for (int i = 0; i < n; i++) {                    // i never moves backwards
        while (j > 0 && txt[i] != pat[j]) j = lps[j - 1];
        if (txt[i] == pat[j]) j++;
        if (j == m) {
            res.push_back(i - m + 1);
            j = lps[j - 1];                          // keep going to find overlapping matches
        }
    }
    return res;
}

vector<int> zSearch(const string& txt, const string& pat) {
    vector<int> res;
    int m = (int)pat.size();
    if (m == 0 || m > (int)txt.size()) return res;
    string s = pat + '$' + txt;                      // '$' must not occur in pat or txt
    int n = (int)s.size();
    vector<int> z(n, 0);
    for (int i = 1, l = 0, r = 0; i < n; i++) {
        if (i < r) z[i] = min(r - i, z[i - l]);      // reuse info from the [l, r) window
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) z[i]++;
        if (i + z[i] > r) { l = i; r = i + z[i]; }
        if (z[i] == m) res.push_back(i - m - 1);     // position in txt
    }
    return res;
}

string show(const vector<int>& v) {
    string out = "[";
    for (size_t i = 0; i < v.size(); i++) out += (i ? ", " : "") + to_string(v[i]);
    return out + "]";
}

int main() {
    vector<tuple<string, string, vector<int>>> tests = {
        {"ababcabcabababd", "ababd", {10}}, {"aaaaa", "aa", {0, 1, 2, 3}}, {"abc", "d", {}}};
    for (auto& [t, p, expected] : tests)
        cout << t << " / " << p << ": expected " << show(expected) << " vs got KMP " << show(kmpSearch(t, p))
             << ", Z " << show(zSearch(t, p)) << "\n";
    return 0;
}
