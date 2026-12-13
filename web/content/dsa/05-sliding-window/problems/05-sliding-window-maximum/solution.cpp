// Problem: Sliding Window Maximum (LeetCode 239)
// Approach: Monotonic decreasing deque of indices. Front = max of current window.
// Time: O(n) (each index pushed/popped once)   Space: O(k)
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<int> maxSlidingWindow(const vector<int>& nums, int k) {
        deque<int> dq;            // indices; nums[dq[0]] > nums[dq[1]] > ...
        vector<int> result;
        for (int i = 0; i < (int)nums.size(); i++) {
            // 1) Drop the front if it has slid out of the window [i-k+1, i].
            if (!dq.empty() && dq.front() <= i - k) dq.pop_front();
            // 2) Smaller-or-equal older values can never be a max again -> discard.
            while (!dq.empty() && nums[dq.back()] <= nums[i]) dq.pop_back();
            dq.push_back(i);
            // 3) Once the first full window is formed, the front is its maximum.
            if (i >= k - 1) result.push_back(nums[dq.front()]);
        }
        return result;
    }
};

static void print(const vector<int>& v) {
    cout << "[";
    for (size_t i = 0; i < v.size(); i++) cout << v[i] << (i + 1 < v.size() ? "," : "");
    cout << "]\n";
}

int main() {
    Solution sol;
    print(sol.maxSlidingWindow({1, 3, -1, -3, 5, 3, 6, 7}, 3));  // expected [3,3,5,5,6,7]
    print(sol.maxSlidingWindow({1}, 1));                          // expected [1]
    print(sol.maxSlidingWindow({9, 8, 7, 6}, 2));                 // expected [9,8,7]
    return 0;
}
