// Problem : Move Zeroes (LeetCode 283)
// Approach: Write pointer — swap each non-zero into the next free slot at the front.
// Time    : O(n)
// Space   : O(1)
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    void moveZeroes(vector<int>& nums) {
        int w = 0;                                  // next slot for a non-zero
        for (int r = 0; r < (int)nums.size(); r++) {
            if (nums[r] != 0) {
                if (w != r) swap(nums[w], nums[r]); // skip self-swap to save writes
                w++;
            }
            // invariant: nums[0..w-1] non-zeros in order, nums[w..r] are zeros
        }
    }
};

void print(const vector<int>& v) {
    cout << '[';
    for (int i = 0; i < (int)v.size(); i++) cout << v[i] << (i + 1 < (int)v.size() ? ", " : "");
    cout << ']';
}

int main() {
    Solution sol;
    vector<pair<vector<int>, vector<int>>> tests = {
        {{0, 1, 0, 3, 12}, {1, 3, 12, 0, 0}},
        {{0}, {0}},
        {{4, 2, 0, 0, 1}, {4, 2, 1, 0, 0}},
        {{1, 2, 3}, {1, 2, 3}},
    };
    for (auto& [nums, expected] : tests) {
        sol.moveZeroes(nums);
        print(nums); cout << "  expected "; print(expected); cout << '\n';
    }
    return 0;
}
