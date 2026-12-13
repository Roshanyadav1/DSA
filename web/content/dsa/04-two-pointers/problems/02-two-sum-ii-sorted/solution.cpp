// Problem : Two Sum II - Input Array Is Sorted (LeetCode 167)
// Approach: Converging two pointers — too big: r--, too small: l++.
// Time    : O(n)
// Space   : O(1)
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<int> twoSum(vector<int>& numbers, int target) {
        int l = 0, r = (int)numbers.size() - 1;
        while (l < r) {                              // l < r: two DIFFERENT elements
            int sum = numbers[l] + numbers[r];
            if (sum == target) return {l + 1, r + 1}; // problem wants 1-based indices
            if (sum < target) l++;                   // numbers[l] too small for any partner
            else r--;                                // numbers[r] too big for any partner
        }
        return {};                                   // guaranteed not to happen
    }
};

int main() {
    Solution sol;
    vector<tuple<vector<int>, int, string>> tests = {
        {{2, 7, 11, 15}, 9, "[1, 2]"},
        {{2, 3, 4}, 6, "[1, 3]"},
        {{-1, 0}, -1, "[1, 2]"},
        {{1, 1, 3}, 2, "[1, 2]"},
    };
    for (auto& [nums, target, expected] : tests) {
        auto res = sol.twoSum(nums, target);
        cout << "target " << target << " -> [" << res[0] << ", " << res[1] << "]  expected " << expected << '\n';
    }
    return 0;
}
