// Problem : Two Sum (LeetCode 1)
// Approach: One-pass hash map value -> index; look up the complement before inserting.
// Time    : O(n) average
// Space   : O(n)
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<int> twoSum(vector<int>& nums, int target) {
        unordered_map<int, int> seen;               // value -> index where we saw it
        seen.reserve(nums.size());                  // avoid rehashing while inserting
        for (int i = 0; i < (int)nums.size(); i++) {
            int need = target - nums[i];            // the partner we're looking for
            auto it = seen.find(need);
            if (it != seen.end())
                return {it->second, i};             // partner appeared earlier
            seen[nums[i]] = i;                      // insert AFTER checking: no self-pairing
        }
        return {};                                  // problem guarantees we never get here
    }
};

int main() {
    Solution sol;
    vector<tuple<vector<int>, int, string>> tests = {
        {{2, 7, 11, 15}, 9, "[0, 1]"},
        {{3, 2, 4}, 6, "[1, 2]"},
        {{3, 3}, 6, "[0, 1]"},
        {{-3, 4, 3, 90}, 0, "[0, 2]"},
    };
    for (auto& [nums, target, expected] : tests) {
        auto r = sol.twoSum(nums, target);
        cout << "target " << target << " -> [" << r[0] << ", " << r[1] << "]  expected " << expected << '\n';
    }
    return 0;
}
