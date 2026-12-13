// #14 Two Sum problem
// Approach: one pass with a hash map (value -> index); look up the complement before inserting.
// Time: O(n) average   Space: O(n)
#include <bits/stdc++.h>
using namespace std;

vector<int> twoSum(const vector<int>& nums, int target) {
    unordered_map<int, int> seen;             // value -> index
    for (int i = 0; i < (int)nums.size(); i++) {
        auto it = seen.find(target - nums[i]);
        if (it != seen.end()) return {it->second, i};
        seen[nums[i]] = i;                    // insert after the lookup so x never pairs with itself
    }
    return {-1, -1};
}

string str(const vector<int>& v) { return "[" + to_string(v[0]) + "," + to_string(v[1]) + "]"; }

int main() {
    vector<tuple<vector<int>, int, vector<int>>> tests = {
        {{2, 7, 11, 15}, 9, {0, 1}},
        {{3, 2, 4}, 6, {1, 2}},
        {{3, 3}, 6, {0, 1}},
    };
    for (auto& [nums, target, expected] : tests)
        cout << "expected " << str(expected) << " vs got " << str(twoSum(nums, target)) << '\n';
}
