/*
 * Problem : Single Number (LeetCode 136)
 * Approach: XOR all elements. x ^ x = 0 and x ^ 0 = x, and XOR is order-independent,
 *           so every pair cancels and only the single element remains.
 * Time    : O(n)
 * Space   : O(1)
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int singleNumber(vector<int>& nums) {
        int result = 0;                           // 0 is the XOR identity
        for (int x : nums) result ^= x;           // pairs cancel to 0
        return result;
    }

    // Bonus: Single Number III (two singles, others twice) using the lowest differing bit
    vector<int> singleNumberIII(vector<int>& nums) {
        unsigned int diff = 0;
        for (int x : nums) diff ^= (unsigned int)x;   // diff = a ^ b (non-zero)
        unsigned int low = diff & (~diff + 1);        // lowest set bit (same as diff & -diff)
        int a = 0, b = 0;
        for (int x : nums) {
            if ((unsigned int)x & low) a ^= x;        // group with the bit set
            else b ^= x;                              // group with the bit clear
        }
        return {min(a, b), max(a, b)};
    }
};

int main() {
    Solution s;
    vector<pair<vector<int>, int>> tests = {
        {{2, 2, 1}, 1},
        {{4, 1, 2, 1, 2}, 4},
        {{-3, 7, 7}, -3},
        {{1}, 1},
    };
    for (auto& [nums, expected] : tests) {
        cout << "nums = [";
        for (size_t i = 0; i < nums.size(); i++) cout << nums[i] << (i + 1 < nums.size() ? ", " : "");
        cout << "] -> " << s.singleNumber(nums) << " (expected " << expected << ")\n";
    }
    vector<int> three = {1, 2, 1, 3, 2, 5};
    vector<int> res = s.singleNumberIII(three);
    cout << "Single Number III on [1, 2, 1, 3, 2, 5] -> [" << res[0] << ", " << res[1]
         << "] (expected [3, 5])\n";
    return 0;
}
