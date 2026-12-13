// Problem : Container With Most Water (LeetCode 11)
// Approach: Start widest; always move the shorter wall inward (only move that can increase area).
// Time    : O(n)
// Space   : O(1)
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int maxArea(vector<int>& height) {
        int l = 0, r = (int)height.size() - 1;
        long long best = 0;
        while (l < r) {
            long long h = min(height[l], height[r]);   // water level limited by shorter wall
            best = max(best, h * (r - l));             // area = height * width
            if (height[l] < height[r]) l++;            // shorter wall can't do better with any
            else r--;                                  // narrower partner -> discard it
        }
        return (int)best;
    }
};

int main() {
    Solution sol;
    vector<pair<vector<int>, int>> tests = {
        {{1, 8, 6, 2, 5, 4, 8, 3, 7}, 49},
        {{1, 1}, 1},
        {{4, 3, 2, 1, 4}, 16},
        {{1, 2, 1}, 2},
    };
    for (auto& [h, expected] : tests)
        cout << "maxArea = " << sol.maxArea(h) << "  (expected " << expected << ")\n";
    return 0;
}
