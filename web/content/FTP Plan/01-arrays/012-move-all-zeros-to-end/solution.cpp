// #12 Move all zeros to end
// Approach: read/write pointers. Swap each non-zero into the write slot w.
// Time: O(n)   Space: O(1)
#include <bits/stdc++.h>
using namespace std;

void moveZeroes(vector<int>& nums) {
    int w = 0;                                // next slot for a non-zero
    for (int r = 0; r < (int)nums.size(); r++)
        if (nums[r] != 0) swap(nums[w++], nums[r]);
}

string str(const vector<int>& v) {
    string s = "[";
    for (size_t i = 0; i < v.size(); i++) s += to_string(v[i]) + (i + 1 < v.size() ? "," : "");
    return s + "]";
}

int main() {
    vector<pair<vector<int>, vector<int>>> tests = {
        {{0, 1, 0, 3, 12}, {1, 3, 12, 0, 0}},
        {{0}, {0}},
        {{4, 2, 0, 0, -1}, {4, 2, -1, 0, 0}},
    };
    for (auto& [nums, expected] : tests) {
        moveZeroes(nums);
        cout << "expected " << str(expected) << " vs got " << str(nums) << '\n';
    }
}
