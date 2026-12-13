// Problem : Maximum Subarray (LeetCode 53)
// Approach: Kadane's algorithm — at each index either extend the previous run or restart.
// Time    : O(n)
// Space   : O(1)
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int maxSubArray(vector<int>& nums) {
        int cur = nums[0];    // best sum of a subarray ENDING at the current index
        int best = nums[0];   // best sum seen anywhere (init with nums[0], not 0: all-negative case)
        for (int i = 1; i < (int)nums.size(); i++) {
            cur = max(nums[i], cur + nums[i]);  // restart at i, or extend previous run
            best = max(best, cur);
        }
        return best;
    }

    // Variant: also return the [start, end] indices of the best subarray.
    tuple<int, int, int> maxSubArrayWithIndices(const vector<int>& nums) {
        int cur = nums[0], best = nums[0];
        int start = 0, bestL = 0, bestR = 0;
        for (int i = 1; i < (int)nums.size(); i++) {
            if (nums[i] > cur + nums[i]) {   // previous run is negative -> restart here
                cur = nums[i];
                start = i;
            } else {
                cur += nums[i];
            }
            if (cur > best) { best = cur; bestL = start; bestR = i; }
        }
        return {best, bestL, bestR};
    }
};

int main() {
    Solution sol;
    vector<pair<vector<int>, int>> tests = {
        {{-2, 1, -3, 4, -1, 2, 1, -5, 4}, 6},
        {{1}, 1},
        {{5, 4, -1, 7, 8}, 23},
        {{-3, -1, -2}, -1},
    };
    for (auto& [nums, expected] : tests) {
        auto [s, l, r] = sol.maxSubArrayWithIndices(nums);
        cout << "maxSubArray = " << sol.maxSubArray(nums) << " (expected " << expected << ")"
             << "  subarray indices [" << l << ", " << r << "] sum " << s << '\n';
    }
    return 0;
}
