// Problem: Find First and Last Position of Element in Sorted Array (LeetCode 34)
// Approach: Two "first true" binary searches:
//           first = first index with nums[i] >= target
//           last  = (first index with nums[i] > target) - 1
// Time: O(log n)   Space: O(1)
#include <bits/stdc++.h>
using namespace std;

class Solution {
    // First index i with nums[i] >= x (or nums[i] > x when strict == true). Returns n if none.
    int firstAtLeast(const vector<int>& nums, int x, bool strict) {
        int lo = 0, hi = nums.size();              // answer lies in [0, n]
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;          // rounds down -> loop always shrinks
            bool ok = strict ? nums[mid] > x : nums[mid] >= x;
            if (ok) hi = mid;                      // mid may be the answer, keep it
            else lo = mid + 1;                     // mid is too small, discard it
        }
        return lo;
    }

public:
    vector<int> searchRange(const vector<int>& nums, int target) {
        int first = firstAtLeast(nums, target, false);
        if (first == (int)nums.size() || nums[first] != target) return {-1, -1};  // absent
        int last = firstAtLeast(nums, target, true) - 1;   // element just before first '>'
        return {first, last};
    }
};

int main() {
    Solution sol;
    vector<int> nums = {5, 7, 7, 8, 8, 10};
    auto show = [](const vector<int>& r) { cout << "[" << r[0] << "," << r[1] << "]\n"; };
    show(sol.searchRange(nums, 8));   // expected [3,4]
    show(sol.searchRange(nums, 6));   // expected [-1,-1]
    show(sol.searchRange({}, 0));     // expected [-1,-1]
    return 0;
}
