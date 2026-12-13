// #59 Rabin-Karp string matching
// Approach: polynomial rolling hash of each m-length window; on hash match verify directly.
// Time: O(n + m) expected (O(n*m) worst case with collisions)   Space: O(1) extra
#include <bits/stdc++.h>
using namespace std;

vector<int> rabinKarp(const string& txt, const string& pat) {
    vector<int> res;
    int n = (int)txt.size(), m = (int)pat.size();
    if (m == 0 || m > n) return res;
    const long long B = 256, M = 1'000'000'007LL;
    long long power = 1;                              // B^(m-1) mod M: weight of the leading char
    for (int i = 0; i < m - 1; i++) power = power * B % M;

    long long hp = 0, ht = 0;
    for (int i = 0; i < m; i++) {
        hp = (hp * B + (unsigned char)pat[i]) % M;
        ht = (ht * B + (unsigned char)txt[i]) % M;
    }
    for (int i = 0; i + m <= n; i++) {
        if (hp == ht && txt.compare(i, m, pat) == 0)  // verify to rule out collisions
            res.push_back(i);
        if (i + m < n) {
            // remove txt[i], shift left by one "digit", add txt[i+m]
            ht = (ht - (unsigned char)txt[i] * power % M + M) % M;   // +M keeps it non-negative
            ht = (ht * B + (unsigned char)txt[i + m]) % M;
        }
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
        {"GEEKSFORGEEKS", "GEEK", {0, 8}}, {"AABAACAADAABAABA", "AABA", {0, 9, 12}}, {"AAAA", "AA", {0, 1, 2}}, {"ABC", "ABCD", {}}};
    for (auto& [t, p, expected] : tests)
        cout << t << " / " << p << ": expected " << show(expected) << " vs got " << show(rabinKarp(t, p)) << "\n";
    return 0;
}
