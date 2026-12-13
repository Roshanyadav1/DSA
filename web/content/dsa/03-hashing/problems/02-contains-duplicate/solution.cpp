// Problem : Contains Duplicate (LeetCode 217)
// Approach: Hash set; insert() reports whether the value was already present.
// Time    : O(n) average
// Space   : O(n)
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    bool containsDuplicate(vector<int>& nums) {
        unordered_set<int> seen;
        seen.reserve(nums.size());
        for (int x : nums) {
            // insert returns {iterator, inserted?}; inserted == false -> duplicate
            if (!seen.insert(x).second) return true;
        }
        return false;
    }

    // Alternative O(n log n) time, O(1) extra space (mutates a copy here for the demo).
    bool containsDuplicateSort(vector<int> nums) {
        sort(nums.begin(), nums.end());
        for (int i = 1; i < (int)nums.size(); i++)
            if (nums[i] == nums[i - 1]) return true;   // duplicates end up adjacent
        return false;
    }
};

int main() {
    Solution sol;
    cout << boolalpha;
    vector<pair<vector<int>, bool>> tests = {
        {{1, 2, 3, 1}, true},
        {{1, 2, 3, 4}, false},
        {{1, 1, 1, 3, 3, 4, 3, 2, 4, 2}, true},
        {{7}, false},
    };
    for (auto& [nums, expected] : tests)
        cout << sol.containsDuplicate(nums) << " (sort: " << sol.containsDuplicateSort(nums)
             << ")  expected " << expected << '\n';
    return 0;
}
