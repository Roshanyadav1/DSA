// #19 Sort 0s, 1s, 2s (Dutch National Flag)
// Approach: three pointers. [0,low) = 0s, [low,mid) = 1s, [mid,high] = unknown, (high,n) = 2s.
// Time: O(n), one pass   Space: O(1)
#include <bits/stdc++.h>
using namespace std;

void sortColors(vector<int>& nums) {
    int low = 0, mid = 0, high = (int)nums.size() - 1;
    while (mid <= high) {
        if (nums[mid] == 0) swap(nums[low++], nums[mid++]);  // the swapped-in value is a known 1 (or itself)
        else if (nums[mid] == 1) mid++;
        else swap(nums[mid], nums[high--]);                  // don't move mid: the new value is unchecked
    }
}

string str(const vector<int>& v) {
    string s = "[";
    for (size_t i = 0; i < v.size(); i++) s += to_string(v[i]) + (i + 1 < v.size() ? "," : "");
    return s + "]";
}

int main() {
    vector<pair<vector<int>, vector<int>>> tests = {
        {{2, 0, 2, 1, 1, 0}, {0, 0, 1, 1, 2, 2}},
        {{2, 0, 1}, {0, 1, 2}},
        {{1}, {1}},
        {{2, 2, 0, 0}, {0, 0, 2, 2}},
    };
    for (auto& [nums, expected] : tests) {
        sortColors(nums);
        cout << "expected " << str(expected) << " vs got " << str(nums) << '\n';
    }
}
