// Problem: Find Peak Element (LeetCode 162)
// Approach: Binary search on the slope. If nums[mid] < nums[mid+1] we are climbing,
//           so a peak must exist to the right; otherwise one exists at mid or to the left.
// Time: O(log n)   Space: O(1)
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int findPeakElement(const vector<int>& nums) {
        int lo = 0, hi = (int)nums.size() - 1;
        while (lo < hi) {                       // stop when one candidate remains
            int mid = lo + (hi - lo) / 2;       // mid < hi, so mid + 1 is in range
            if (nums[mid] < nums[mid + 1])
                lo = mid + 1;                   // uphill -> peak on the right
            else
                hi = mid;                       // downhill -> mid could be the peak
        }
        return lo;
    }
};

int main() {
    Solution sol;
    cout << sol.findPeakElement({1, 2, 3, 1}) << "\n";            // expected 2
    cout << sol.findPeakElement({1, 2, 1, 3, 5, 6, 4}) << "\n";   // expected 5 (1 is also valid)
    cout << sol.findPeakElement({5, 4, 3}) << "\n";               // expected 0
    return 0;
}
