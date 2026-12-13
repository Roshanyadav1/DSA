// #24 Trapping Rain Water problem
// Approach: Two pointers with running leftMax / rightMax; process the shorter side, whose
//           water level is fully determined by its own running max.
// Time    : O(n)
// Space   : O(1)
#include <bits/stdc++.h>
using namespace std;

long long trap(const vector<int>& height) {
    int l = 0, r = (int)height.size() - 1;
    int leftMax = 0, rightMax = 0;
    long long water = 0;
    while (l < r) {
        if (height[l] < height[r]) {
            // a wall >= height[r] > height[l] exists on the right, so leftMax decides bar l
            leftMax = max(leftMax, height[l]);
            water += leftMax - height[l];
            l++;
        } else {
            rightMax = max(rightMax, height[r]);
            water += rightMax - height[r];
            r--;
        }
    }
    return water;
}

int main() {
    vector<pair<vector<int>, long long>> tests = {
        {{0, 1, 0, 2, 1, 0, 1, 3, 2, 1, 2, 1}, 6},
        {{4, 2, 0, 3, 2, 5}, 9},
        {{3, 2, 1}, 0},
    };
    for (auto& [h, expected] : tests)
        cout << "expected " << expected << " vs got " << trap(h) << '\n';
}
