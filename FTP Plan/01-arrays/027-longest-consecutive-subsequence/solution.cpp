// #27 Longest consecutive subsequence
// Approach: Hash set; only walk forward from run starts (values whose predecessor is absent).
// Time    : O(n) average
// Space   : O(n)
#include <bits/stdc++.h>
using namespace std;

int longestConsecutive(const vector<int>& nums) {
    unordered_set<int> st(nums.begin(), nums.end());   // dedupes, O(1) membership
    int best = 0;
    for (int x : st) {
        if (x != INT_MIN && st.count(x - 1)) continue;  // not a run start, someone else counts it
        int y = x, len = 1;
        while (y != INT_MAX && st.count(y + 1)) {        // guard y + 1 overflow
            y++;
            len++;
        }
        best = max(best, len);
    }
    return best;
}

int main() {
    vector<pair<vector<int>, int>> tests = {
        {{100, 4, 200, 1, 3, 2}, 4},
        {{0, 3, 7, 2, 5, 8, 4, 6, 0, 1}, 9},
        {{}, 0},
        {{1, 2, 2, 3}, 3},
    };
    for (auto& [nums, expected] : tests)
        cout << "expected " << expected << " vs got " << longestConsecutive(nums) << '\n';
}
