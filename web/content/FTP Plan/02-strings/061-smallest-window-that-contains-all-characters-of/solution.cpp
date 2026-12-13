// #61 Smallest window that contains all characters of another string
// Approach: sliding window with need[26] and a `required` counter; expand r, shrink l while valid.
//           Strict '<' keeps the leftmost window among equal lengths. Returns "-1" if none (GFG).
// Time: O(|s| + |p|)   Space: O(1) (26 counters)
#include <bits/stdc++.h>
using namespace std;

string smallestWindow(const string& s, const string& p) {
    if (p.size() > s.size()) return "-1";
    int need[26] = {0};
    for (char c : p) need[c - 'a']++;
    int required = (int)p.size();             // characters of p still uncovered
    int l = 0, bestStart = -1, bestLen = INT_MAX;
    for (int r = 0; r < (int)s.size(); r++) {
        if (need[s[r] - 'a']-- > 0) required--;   // covered one required copy
        while (required == 0) {
            if (r - l + 1 < bestLen) { bestLen = r - l + 1; bestStart = l; }
            if (++need[s[l] - 'a'] > 0) required++;  // dropped a needed copy -> window breaks
            l++;
        }
    }
    return bestStart == -1 ? "-1" : s.substr(bestStart, bestLen);
}

int main() {
    vector<tuple<string, string, string>> tests = {
        {"timetopractice", "toc", "toprac"}, {"zoomlazapzo", "oza", "apzo"}, {"zoom", "zooe", "-1"}, {"abab", "ab", "ab"}};
    for (auto& [s, p, expected] : tests)
        cout << "s=\"" << s << "\", p=\"" << p << "\": expected \"" << expected << "\" vs got \""
             << smallestWindow(s, p) << "\"\n";
    return 0;
}
