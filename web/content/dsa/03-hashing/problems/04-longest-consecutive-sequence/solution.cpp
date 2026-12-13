// Problem : Longest Consecutive Sequence (LeetCode 128)
// Approach: Hash set; only walk forward from numbers whose predecessor is absent (run starts).
// Time    : O(n) average (each number visited by at most one walk)
// Space   : O(n)
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int longestConsecutive(vector<int>& nums) {
        unordered_set<int> st(nums.begin(), nums.end());   // O(1) membership, dedupes
        int best = 0;
        for (int x : st) {                                 // iterate the SET, not the array
            // x-1 present -> x is in the middle of a run, someone else will count it.
            // (x != INT_MIN guards against overflow when computing x-1.)
            if (x != INT_MIN && st.count(x - 1)) continue;
            int y = x, len = 1;
            while (y != INT_MAX && st.count(y + 1)) {      // extend the run (guard y+1 overflow)
                y++;
                len++;
            }
            best = max(best, len);
        }
        return best;
    }
};

int main() {
    Solution sol;
    vector<pair<vector<int>, int>> tests = {
        {{100, 4, 200, 1, 3, 2}, 4},
        {{0, 3, 7, 2, 5, 8, 4, 6, 0, 1}, 9},
        {{}, 0},
        {{1, 2, 2, 3}, 3},
        {{-1, 0, 1}, 3},
        {{INT_MAX, INT_MIN, INT_MAX - 1}, 2},
    };
    for (auto& [nums, expected] : tests)
        cout << "longestConsecutive = " << sol.longestConsecutive(nums) << "  (expected " << expected << ")\n";
    return 0;
}
