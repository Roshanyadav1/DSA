// Problem: Search in Rotated Sorted Array (LeetCode 33)
// Approach: Modified binary search - at every mid one half is sorted; check whether the
//           target lies in that sorted half's range and discard the other half accordingly.
// Time: O(log n)   Space: O(1)
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int search(const vector<int>& nums, int target) {
        int lo = 0, hi = (int)nums.size() - 1;
        while (lo <= hi) {
            int mid = lo + (hi - lo) / 2;
            if (nums[mid] == target) return mid;
            if (nums[lo] <= nums[mid]) {                       // left half [lo, mid] is sorted
                if (nums[lo] <= target && target < nums[mid])  // target inside that sorted range
                    hi = mid - 1;
                else
                    lo = mid + 1;
            } else {                                           // right half [mid, hi] is sorted
                if (nums[mid] < target && target <= nums[hi])
                    lo = mid + 1;
                else
                    hi = mid - 1;
            }
        }
        return -1;
    }
};

int main() {
    Solution sol;
    vector<int> nums = {4, 5, 6, 7, 0, 1, 2};
    cout << sol.search(nums, 0) << "\n";     // expected 4
    cout << sol.search(nums, 3) << "\n";     // expected -1
    cout << sol.search({1}, 0) << "\n";      // expected -1
    return 0;
}
