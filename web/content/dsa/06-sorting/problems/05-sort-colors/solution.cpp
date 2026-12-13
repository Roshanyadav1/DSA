// Problem: Sort Colors (LeetCode 75)
// Approach: Dutch National Flag 3-way partition in one pass.
//           [0, low) = 0s, [low, mid) = 1s, [mid, high] = unknown, (high, n-1] = 2s
// Time: O(n)   Space: O(1)
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    void sortColors(vector<int>& nums) {
        int low = 0, mid = 0, high = (int)nums.size() - 1;
        while (mid <= high) {                     // unknown region not empty
            if (nums[mid] == 0) {
                swap(nums[low++], nums[mid++]);   // grow zeros; element from low is a known 1
            } else if (nums[mid] == 1) {
                mid++;                            // 1 is already in the middle region
            } else {
                swap(nums[mid], nums[high--]);    // grow twos; do NOT advance mid:
                                                  // the swapped-in value is still unknown
            }
        }
    }
};

static void print(const vector<int>& v) {
    cout << "[";
    for (size_t i = 0; i < v.size(); i++) cout << v[i] << (i + 1 < v.size() ? "," : "");
    cout << "]\n";
}

int main() {
    Solution sol;
    vector<vector<int>> tests = {{2, 0, 2, 1, 1, 0}, {2, 0, 1}, {1}};
    // expected: [0,0,1,1,2,2] | [0,1,2] | [1]
    for (auto& t : tests) {
        sol.sortColors(t);
        print(t);
    }
    return 0;
}
