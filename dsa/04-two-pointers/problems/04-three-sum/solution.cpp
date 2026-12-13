// Problem : 3Sum (LeetCode 15)
// Approach: Sort; fix nums[i]; converging two pointers on the rest; skip duplicates.
// Time    : O(n^2)
// Space   : O(1) extra (excluding output; sort uses O(log n))
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<vector<int>> threeSum(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        int n = nums.size();
        vector<vector<int>> res;
        for (int i = 0; i + 2 < n; i++) {
            if (nums[i] > 0) break;                          // smallest is positive -> no zero sum
            if (i > 0 && nums[i] == nums[i - 1]) continue;   // same anchor value -> same triplets
            int l = i + 1, r = n - 1;
            while (l < r) {
                int sum = nums[i] + nums[l] + nums[r];
                if (sum < 0) l++;                            // need a bigger sum
                else if (sum > 0) r--;                       // need a smaller sum
                else {
                    res.push_back({nums[i], nums[l], nums[r]});
                    l++; r--;
                    while (l < r && nums[l] == nums[l - 1]) l++;  // skip duplicate second values
                    while (l < r && nums[r] == nums[r + 1]) r--;  // skip duplicate third values
                }
            }
        }
        return res;
    }
};

void print(const vector<vector<int>>& v) {
    cout << '[';
    for (int i = 0; i < (int)v.size(); i++) {
        cout << '[' << v[i][0] << ',' << v[i][1] << ',' << v[i][2] << ']';
        if (i + 1 < (int)v.size()) cout << ", ";
    }
    cout << ']';
}

int main() {
    Solution sol;
    vector<pair<vector<int>, string>> tests = {
        {{-1, 0, 1, 2, -1, -4}, "[[-1,-1,2], [-1,0,1]]"},
        {{0, 1, 1}, "[]"},
        {{0, 0, 0, 0}, "[[0,0,0]]"},
        {{-2, 0, 0, 2, 2}, "[[-2,0,2]]"},
    };
    for (auto& [nums, expected] : tests) {
        print(sol.threeSum(nums));
        cout << "  expected " << expected << '\n';
    }
    return 0;
}
