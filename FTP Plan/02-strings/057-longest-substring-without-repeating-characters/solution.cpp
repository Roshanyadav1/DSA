// #57 Longest substring without repeating characters
// Approach: sliding window; jump `left` past the previous occurrence of s[right] using a last-seen table.
// Time: O(n)   Space: O(1) (256-entry table)
#include <bits/stdc++.h>
using namespace std;

int lengthOfLongestSubstring(const string& s) {
    vector<int> lastSeen(256, -1);
    int left = 0, best = 0;
    for (int right = 0; right < (int)s.size(); right++) {
        unsigned char c = (unsigned char)s[right];
        if (lastSeen[c] >= left) left = lastSeen[c] + 1;   // only a repeat INSIDE the window matters
        lastSeen[c] = right;
        best = max(best, right - left + 1);
    }
    return best;
}

int main() {
    vector<pair<string, int>> tests = {{"abcabcbb", 3}, {"bbbbb", 1}, {"pwwkew", 3}, {"", 0}, {"abba", 2}};
    for (auto& [s, expected] : tests)
        cout << "\"" << s << "\": expected " << expected << " vs got " << lengthOfLongestSubstring(s) << "\n";
    return 0;
}
