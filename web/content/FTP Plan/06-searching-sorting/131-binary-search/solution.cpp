// #131 Binary Search
// Approach: closed window [lo, hi]; compare nums[mid] with target and discard the half that
//           cannot contain it.
// Time: O(log n)   Space: O(1)
#include <bits/stdc++.h>
using namespace std;

int binarySearch(const vector<int>& nums, int target) {
    int lo = 0, hi = (int)nums.size() - 1;
    while (lo <= hi) {                    // window [lo, hi] is non-empty
        int mid = lo + (hi - lo) / 2;     // overflow-safe midpoint
        if (nums[mid] == target) return mid;
        if (nums[mid] < target) lo = mid + 1;   // target lies to the right
        else hi = mid - 1;                      // target lies to the left
    }
    return -1;
}

int main() {
    vector<int> nums = {-1, 0, 3, 5, 9, 12};
    cout << "target 9: expected 4 vs got " << binarySearch(nums, 9) << "\n";
    cout << "target 2: expected -1 vs got " << binarySearch(nums, 2) << "\n";
    cout << "empty:    expected -1 vs got " << binarySearch({}, 5) << "\n";
    return 0;
}
