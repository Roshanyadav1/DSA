// #55 Minimum window substring
// Approach: sliding window with need[] counts and a `missing` counter; expand r, shrink l while valid.
// Time: O(|s| + |t|)   Space: O(1) (128-entry table)
#include <bits/stdc++.h>
using namespace std;

string minWindow(const string& s, const string& t) {
    if (t.size() > s.size()) return "";
    int need[128] = {0};
    for (char c : t) need[(int)c]++;
    int missing = (int)t.size();          // chars of t not yet covered by the window
    int l = 0, bestStart = 0, bestLen = INT_MAX;
    for (int r = 0; r < (int)s.size(); r++) {
        if (need[(int)s[r]] > 0) missing--;   // this char was still required
        need[(int)s[r]]--;                    // negative => surplus in the window
        while (missing == 0) {                // window covers t: try to shrink
            if (r - l + 1 < bestLen) { bestLen = r - l + 1; bestStart = l; }
            need[(int)s[l]]++;
            if (need[(int)s[l]] > 0) missing++;   // removed a required char
            l++;
        }
    }
    return bestLen == INT_MAX ? "" : s.substr(bestStart, bestLen);
}

int main() {
    vector<tuple<string, string, string>> tests = {
        {"ADOBECODEBANC", "ABC", "BANC"}, {"a", "a", "a"}, {"a", "aa", ""}, {"aaflslflsldkalskaaa", "aaa", "aaa"}};
    for (auto& [s, t, expected] : tests)
        cout << "s=\"" << s << "\", t=\"" << t << "\": expected \"" << expected << "\" vs got \""
             << minWindow(s, t) << "\"\n";
    return 0;
}
