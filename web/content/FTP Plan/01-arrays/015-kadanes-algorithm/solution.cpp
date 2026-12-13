// #15 Kadane's Algorithm (max subarray sum)
// Approach: at each index either extend the running subarray or restart at the current element.
// Time: O(n)   Space: O(1)
#include <bits/stdc++.h>
using namespace std;

long long maxSubArray(const vector<int>& nums) {
    long long cur = nums[0], best = nums[0];  // start with nums[0] so all-negative arrays work
    for (size_t i = 1; i < nums.size(); i++) {
        cur = max<long long>(nums[i], cur + nums[i]);  // extend or restart
        best = max(best, cur);
    }
    return best;
}

int main() {
    vector<pair<vector<int>, long long>> tests = {
        {{-2, 1, -3, 4, -1, 2, 1, -5, 4}, 6},
        {{-3, -1, -2}, -1},
        {{5, 4, -1, 7, 8}, 23},
    };
    for (auto& [nums, expected] : tests)
        cout << "expected " << expected << " vs got " << maxSubArray(nums) << '\n';
}
