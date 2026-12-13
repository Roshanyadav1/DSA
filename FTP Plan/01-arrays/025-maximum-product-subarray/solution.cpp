// #25 Maximum product subarray
// Approach: Kadane variant tracking both max and min product ending at i (a negative swaps them).
// Time    : O(n)
// Space   : O(1)
#include <bits/stdc++.h>
using namespace std;

long long maxProduct(const vector<int>& nums) {
    long long curMax = nums[0], curMin = nums[0], best = nums[0];
    for (size_t i = 1; i < nums.size(); i++) {
        long long x = nums[i];
        if (x < 0) swap(curMax, curMin);       // negative: smallest becomes largest
        curMax = max(x, curMax * x);           // extend or restart at x
        curMin = min(x, curMin * x);
        best = max(best, curMax);
    }
    return best;
}

int main() {
    vector<pair<vector<int>, long long>> tests = {
        {{2, 3, -2, 4}, 6},
        {{-2, 3, -4}, 24},
        {{-2, 0, -1}, 0},
        {{-3}, -3},
    };
    for (auto& [nums, expected] : tests)
        cout << "expected " << expected << " vs got " << maxProduct(nums) << '\n';
}
