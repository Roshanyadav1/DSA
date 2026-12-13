// #132 First and last occurrence of an element
// Approach: two boundary binary searches. On a match, record the index and keep searching
//           left (first occurrence) or right (last occurrence).
// Time: O(log n)   Space: O(1)
#include <bits/stdc++.h>
using namespace std;

int findBound(const vector<int>& nums, int target, bool isFirst) {
    int lo = 0, hi = (int)nums.size() - 1, ans = -1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (nums[mid] == target) {
            ans = mid;                         // candidate; a better one may exist
            if (isFirst) hi = mid - 1;         // keep looking left
            else lo = mid + 1;                 // keep looking right
        } else if (nums[mid] < target) {
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }
    return ans;
}

vector<int> searchRange(const vector<int>& nums, int target) {
    return {findBound(nums, target, true), findBound(nums, target, false)};
}

string show(const vector<int>& v) {
    return "[" + to_string(v[0]) + "," + to_string(v[1]) + "]";
}

int main() {
    vector<int> nums = {5, 7, 7, 8, 8, 10};
    cout << "target 8: expected [3,4] vs got " << show(searchRange(nums, 8)) << "\n";
    cout << "target 6: expected [-1,-1] vs got " << show(searchRange(nums, 6)) << "\n";
    cout << "all same: expected [0,3] vs got " << show(searchRange({2, 2, 2, 2}, 2)) << "\n";
    return 0;
}
