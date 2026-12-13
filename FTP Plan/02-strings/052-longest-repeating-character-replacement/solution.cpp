// #52 Longest Repeating Character Replacement
// Approach: sliding window; valid iff windowLen - maxFreq <= k. Grow right, slide left by one when invalid.
// Time: O(n)   Space: O(1) (26 counters)
#include <bits/stdc++.h>
using namespace std;

int characterReplacement(const string& s, int k) {
    int cnt[26] = {0};
    int l = 0, maxFreq = 0, best = 0;
    for (int r = 0; r < (int)s.size(); r++) {
        maxFreq = max(maxFreq, ++cnt[s[r] - 'A']);
        // too many letters to change: slide the window (it never shrinks below the best size)
        if ((r - l + 1) - maxFreq > k) {
            cnt[s[l] - 'A']--;
            l++;
        }
        // maxFreq may be stale (too high) after sliding; that only stops growth, never inflates best
        best = max(best, r - l + 1);
    }
    return best;
}

int main() {
    vector<tuple<string, int, int>> tests = {{"ABAB", 2, 4}, {"AABABBA", 1, 4}, {"AAAA", 0, 4}, {"ABCDE", 0, 1}};
    for (auto& [s, k, expected] : tests)
        cout << "\"" << s << "\", k=" << k << ": expected " << expected << " vs got "
             << characterReplacement(s, k) << "\n";
    return 0;
}
