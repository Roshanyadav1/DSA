// Problem: Minimum Size Subarray Sum (LeetCode 209)
// Approach: Variable sliding window ("shortest valid"): expand right, and while the
//           sum is >= target, record the length and shrink from the left.
// Time: O(n)   Space: O(1)
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int minSubArrayLen(int target, const vector<int>& nums) {
        int left = 0, best = INT_MAX;
        long long sum = 0;                      // sum of nums[left..right]
        for (int right = 0; right < (int)nums.size(); right++) {
            sum += nums[right];                 // expand
            while (sum >= target) {             // window is valid -> try to make it shorter
                best = min(best, right - left + 1);
                sum -= nums[left++];            // shrink from the left
            }
        }
        return best == INT_MAX ? 0 : best;      // no valid window -> 0
    }
};

int main() {
    Solution sol;
    cout << sol.minSubArrayLen(7, {2, 3, 1, 2, 4, 3}) << "\n";          // expected 2
    cout << sol.minSubArrayLen(4, {1, 4, 4}) << "\n";                   // expected 1
    cout << sol.minSubArrayLen(11, {1, 1, 1, 1, 1, 1, 1, 1}) << "\n";   // expected 0
    return 0;
}
