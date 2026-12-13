// Problem : Subarray Sum Equals K (LeetCode 560)
// Approach: Prefix sums + hash map counting how many earlier prefixes equal (pre - k).
// Time    : O(n) average
// Space   : O(n)
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int subarraySum(vector<int>& nums, int k) {
        unordered_map<long long, int> cnt;   // prefix sum -> how many times seen
        cnt[0] = 1;                          // empty prefix: allows subarrays starting at index 0
        long long pre = 0;
        int ans = 0;
        for (int x : nums) {
            pre += x;                        // sum of nums[0..j]
            auto it = cnt.find(pre - k);     // earlier prefix p with pre - p == k ?
            if (it != cnt.end()) ans += it->second;
            cnt[pre]++;                      // insert AFTER lookup (k == 0 safety)
        }
        return ans;
    }
};

int main() {
    Solution sol;
    vector<tuple<vector<int>, int, int>> tests = {
        {{1, 1, 1}, 2, 2},
        {{1, 2, 3}, 3, 2},
        {{3, 4, 7, 2, -3, 1, 4, 2}, 7, 4},
        {{1, -1, 0}, 0, 3},
    };
    for (auto& [nums, k, expected] : tests)
        cout << "k=" << k << " -> " << sol.subarraySum(nums, k) << "  (expected " << expected << ")\n";
    return 0;
}
