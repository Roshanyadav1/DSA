// Problem: Binary Search (LeetCode 704)
// Approach: Iterative binary search on the closed interval [lo, hi].
// Time: O(log n)   Space: O(1)
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int search(const vector<int>& nums, int target) {
        int lo = 0, hi = (int)nums.size() - 1;
        while (lo <= hi) {                         // interval [lo, hi] is non-empty
            int mid = lo + (hi - lo) / 2;          // overflow-safe midpoint
            if (nums[mid] == target) return mid;
            if (nums[mid] < target) lo = mid + 1;  // target can only be to the right
            else hi = mid - 1;                     // target can only be to the left
        }
        return -1;                                 // interval empty -> not present
    }
};

int main() {
    Solution sol;
    vector<int> nums = {-1, 0, 3, 5, 9, 12};
    cout << sol.search(nums, 9) << "\n";   // expected 4
    cout << sol.search(nums, 2) << "\n";   // expected -1
    cout << sol.search({5}, 5) << "\n";    // expected 0
    return 0;
}
