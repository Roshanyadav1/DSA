// #70 Suffix Array / Trie problems
// Approach: suffix array by prefix doubling (sort by rank pairs), LCP by Kasai; then
//           longest repeated substring = max LCP, distinct substrings = n(n+1)/2 - sum(LCP).
// Time: O(n log^2 n) for SA + O(n) for LCP   Space: O(n)
#include <bits/stdc++.h>
using namespace std;

vector<int> buildSuffixArray(const string& s) {
    int n = (int)s.size();
    vector<int> sa(n), rnk(n), tmp(n);
    for (int i = 0; i < n; i++) { sa[i] = i; rnk[i] = s[i]; }
    for (int k = 1;; k <<= 1) {
        // key of suffix i = (rank of first k chars, rank of next k chars or -1 if past the end)
        auto key = [&](int i) { return make_pair(rnk[i], i + k < n ? rnk[i + k] : -1); };
        sort(sa.begin(), sa.end(), [&](int a, int b) { return key(a) < key(b); });
        tmp[sa[0]] = 0;
        for (int i = 1; i < n; i++)                         // equal keys share a rank
            tmp[sa[i]] = tmp[sa[i - 1]] + (key(sa[i - 1]) < key(sa[i]) ? 1 : 0);
        rnk = tmp;
        if (rnk[sa[n - 1]] == n - 1) break;                 // all ranks distinct: fully sorted
    }
    return sa;
}

// Kasai: lcp[p] = LCP(suffix sa[p-1], suffix sa[p]); lcp[0] = 0.
vector<int> buildLcp(const string& s, const vector<int>& sa) {
    int n = (int)s.size();
    vector<int> pos(n), lcp(n, 0);
    for (int i = 0; i < n; i++) pos[sa[i]] = i;
    int h = 0;
    for (int i = 0; i < n; i++) {                           // text order, not SA order
        if (pos[i] == 0) { h = 0; continue; }
        int j = sa[pos[i] - 1];                             // previous suffix in sorted order
        while (i + h < n && j + h < n && s[i + h] == s[j + h]) h++;
        lcp[pos[i]] = h;
        if (h > 0) h--;                                     // next suffix keeps at least h-1
    }
    return lcp;
}

string show(const vector<int>& v) {
    string out = "[";
    for (size_t i = 0; i < v.size(); i++) out += (i ? ", " : "") + to_string(v[i]);
    return out + "]";
}

int main() {
    struct Test { string s; vector<int> sa, lcp; string repeat; long long distinct; };
    vector<Test> tests = {
        {"banana", {5, 3, 1, 0, 4, 2}, {0, 1, 3, 0, 0, 2}, "ana", 15},
        {"aaaa", {3, 2, 1, 0}, {0, 1, 2, 3}, "aaa", 4},
        {"abc", {0, 1, 2}, {0, 0, 0}, "", 6}};
    for (auto& t : tests) {
        vector<int> sa = buildSuffixArray(t.s), lcp = buildLcp(t.s, sa);
        int best = 0, at = 0;
        long long n = (long long)t.s.size(), sum = 0;
        for (int i = 0; i < (int)lcp.size(); i++) {
            sum += lcp[i];
            if (lcp[i] > best) { best = lcp[i]; at = sa[i]; }
        }
        string repeat = t.s.substr(at, best);
        long long distinct = n * (n + 1) / 2 - sum;
        cout << "\"" << t.s << "\"\n"
             << "  SA:       expected " << show(t.sa) << " vs got " << show(sa) << "\n"
             << "  LCP:      expected " << show(t.lcp) << " vs got " << show(lcp) << "\n"
             << "  repeat:   expected \"" << t.repeat << "\" vs got \"" << repeat << "\"\n"
             << "  distinct: expected " << t.distinct << " vs got " << distinct << "\n";
    }
    return 0;
}
