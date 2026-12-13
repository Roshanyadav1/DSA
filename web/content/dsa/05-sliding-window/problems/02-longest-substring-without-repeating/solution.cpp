// Problem: Longest Substring Without Repeating Characters (LeetCode 3)
// Approach: Variable sliding window; jump `left` past the previous occurrence
//           of the current character using a last-seen index table.
// Time: O(n)   Space: O(1) (fixed 256-entry table)
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int lengthOfLongestSubstring(const string& s) {
        vector<int> lastSeen(256, -1);    // last index where each byte appeared
        int left = 0, best = 0;
        for (int right = 0; right < (int)s.size(); right++) {
            unsigned char c = s[right];   // unsigned so it's a valid index
            // Only a previous occurrence INSIDE the current window forces a move.
            if (lastSeen[c] >= left) left = lastSeen[c] + 1;
            lastSeen[c] = right;          // remember newest position of c
            best = max(best, right - left + 1);   // window [left, right] is duplicate-free
        }
        return best;
    }
};

int main() {
    Solution sol;
    vector<string> tests = {"abcabcbb", "bbbbb", "pwwkew", "", "abba"};
    // expected:            3           1        3       0    2
    for (auto& s : tests) {
        cout << "\"" << s << "\" -> " << sol.lengthOfLongestSubstring(s) << "\n";
    }
    return 0;
}
