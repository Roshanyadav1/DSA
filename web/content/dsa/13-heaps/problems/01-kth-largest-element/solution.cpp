// Problem : Kth Largest Element in an Array (LeetCode 215)
// Approach: Min-heap holding the k largest values seen so far; its root is the k-th largest.
//           Quickselect (nth_element) shown as the average-O(n) alternative.
// Time    : O(n log k) heap   |  O(n) average quickselect
// Space   : O(k) heap         |  O(1) quickselect
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int findKthLargest(const vector<int>& nums, int k) {
        priority_queue<int, vector<int>, greater<int>> pq;   // min-heap: smallest on top
        for (int x : nums) {
            pq.push(x);
            if ((int)pq.size() > k) pq.pop();   // drop the smallest -> keeps the k largest
        }
        return pq.top();                        // weakest of the k largest = k-th largest
    }

    int findKthLargestQuickselect(vector<int> nums, int k) {   // copy: nth_element reorders
        int target = nums.size() - k;           // k-th largest = index n-k in ascending order
        nth_element(nums.begin(), nums.begin() + target, nums.end());
        return nums[target];
    }
};

int main() {
    Solution sol;
    vector<int> a = {3, 2, 1, 5, 6, 4};
    vector<int> b = {3, 2, 3, 1, 2, 4, 5, 5, 6};
    cout << "Example 1 (k=2): heap = " << sol.findKthLargest(a, 2)
         << ", quickselect = " << sol.findKthLargestQuickselect(a, 2) << "\n";   // 5, 5
    cout << "Example 2 (k=4): heap = " << sol.findKthLargest(b, 4)
         << ", quickselect = " << sol.findKthLargestQuickselect(b, 4) << "\n";   // 4, 4
    return 0;
}
