// Problem : Trapping Rain Water (LeetCode 42)
// Approach: Two pointers with running leftMax / rightMax; always process the shorter side,
//           whose water level is fully determined by its own running max.
// Time    : O(n)
// Space   : O(1)
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int trap(vector<int>& height) {
        int l = 0, r = (int)height.size() - 1;
        int leftMax = 0, rightMax = 0;
        long long water = 0;                     // can exceed int for large inputs
        while (l < r) {
            if (height[l] < height[r]) {
                // a wall >= height[r] > height[l] exists on the right,
                // so the level at l is decided by leftMax alone
                leftMax = max(leftMax, height[l]);
                water += leftMax - height[l];    // 0 if height[l] is the new max
                l++;
            } else {
                rightMax = max(rightMax, height[r]);
                water += rightMax - height[r];
                r--;
            }
        }
        return (int)water;
    }

    // Clearer O(n)-space version: water[i] = min(maxLeft[i], maxRight[i]) - height[i].
    int trapPrefix(const vector<int>& h) {
        int n = h.size();
        if (n == 0) return 0;
        vector<int> maxL(n), maxR(n);
        maxL[0] = h[0];
        for (int i = 1; i < n; i++) maxL[i] = max(maxL[i - 1], h[i]);
        maxR[n - 1] = h[n - 1];
        for (int i = n - 2; i >= 0; i--) maxR[i] = max(maxR[i + 1], h[i]);
        long long water = 0;
        for (int i = 0; i < n; i++) water += min(maxL[i], maxR[i]) - h[i];
        return (int)water;
    }
};

int main() {
    Solution sol;
    vector<pair<vector<int>, int>> tests = {
        {{0, 1, 0, 2, 1, 0, 1, 3, 2, 1, 2, 1}, 6},
        {{4, 2, 0, 3, 2, 5}, 9},
        {{3, 2, 1}, 0},
        {{5}, 0},
    };
    for (auto& [h, expected] : tests)
        cout << "trap = " << sol.trap(h) << " (prefix method: " << sol.trapPrefix(h)
             << ")  expected " << expected << '\n';
    return 0;
}
