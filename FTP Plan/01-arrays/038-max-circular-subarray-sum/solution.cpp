// #38 Max circular subarray sum
// Approach: answer = max(normal Kadane max, total - Kadane min). If everything is negative,
//           total - min describes an empty subarray, so return the Kadane max instead.
// Time: O(n)   Space: O(1)
#include <bits/stdc++.h>
using namespace std;

long long maxCircularSubarraySum(const vector<int>& nums) {
    long long total = 0;
    long long curMax = 0, maxSum = LLONG_MIN;   // Kadane for the maximum
    long long curMin = 0, minSum = LLONG_MAX;   // Kadane for the minimum
    for (int x : nums) {
        total += x;
        curMax = max<long long>(x, curMax + x);
        maxSum = max(maxSum, curMax);
        curMin = min<long long>(x, curMin + x);
        minSum = min(minSum, curMin);
    }
    if (maxSum < 0) return maxSum;              // all negative: wrapped case would be empty
    return max(maxSum, total - minSum);         // wrapped = drop the worst middle block
}

int main() {
    vector<pair<vector<int>, long long>> tests = {
        {{5, -3, 5}, 10},
        {{-3, -2, -3}, -2},
        {{1, -2, 3, -2}, 3},
        {{8, -1, 3, 4}, 15},
    };
    for (auto& [nums, expected] : tests)
        cout << "expected " << expected << " vs got " << maxCircularSubarraySum(nums) << '\n';
    return 0;
}
