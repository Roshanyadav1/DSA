// #44 Remove duplicates from a string
// Approach: seen[256] table + write pointer; keep first occurrence, preserve order, in place.
// Time: O(n)   Space: O(1) (fixed 256-entry table)
#include <bits/stdc++.h>
using namespace std;

string removeDuplicates(string s) {
    bool seen[256] = {false};
    int write = 0;
    for (char c : s) {
        unsigned char u = (unsigned char)c;   // safe non-negative index
        if (!seen[u]) {
            seen[u] = true;
            s[write++] = c;                   // compact kept chars to the front
        }
    }
    s.resize(write);
    return s;
}

int main() {
    vector<pair<string, string>> tests = {
        {"geeksforgeeks", "geksfor"}, {"programming", "progamin"}, {"abcab", "abc"}, {"aaaa", "a"}, {"", ""}};
    for (auto& [s, expected] : tests)
        cout << "\"" << s << "\": expected \"" << expected << "\" vs got \"" << removeDuplicates(s) << "\"\n";
    return 0;
}
