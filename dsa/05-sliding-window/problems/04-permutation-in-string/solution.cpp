// Problem: Permutation in String (LeetCode 567)
// Approach: Fixed-size sliding window of length |s1| over s2, comparing 26-letter counts.
// Time: O(26 * n) = O(n)   Space: O(1)
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    bool checkInclusion(const string& s1, const string& s2) {
        int m = s1.size(), n = s2.size();
        if (m > n) return false;                  // window can't fit
        vector<int> need(26, 0), have(26, 0);
        for (char c : s1) need[c - 'a']++;        // target counts
        for (int r = 0; r < n; r++) {
            have[s2[r] - 'a']++;                  // s2[r] enters the window
            if (r >= m) have[s2[r - m] - 'a']--;  // s2[r-m] leaves -> window length stays m
            if (have == need) return true;        // same counts => permutation found
        }
        return false;
    }
};

int main() {
    Solution sol;
    cout << boolalpha;
    cout << sol.checkInclusion("ab", "eidbaooo") << "\n";   // expected true
    cout << sol.checkInclusion("ab", "eidboaoo") << "\n";   // expected false
    cout << sol.checkInclusion("adc", "dcda") << "\n";      // expected true
    return 0;
}
