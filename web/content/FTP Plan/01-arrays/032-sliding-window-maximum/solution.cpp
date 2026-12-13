// #32 Sliding window maximum
// Approach: monotonic decreasing deque of indices; the front is the max of the current window.
// Time: O(n)   Space: O(k)
#include <bits/stdc++.h>
using namespace std;

vector<int> maxSlidingWindow(const vector<int>& nums, int k) {
    deque<int> dq;                     // indices, values strictly decreasing front -> back
    vector<int> res;
    for (int i = 0; i < (int)nums.size(); i++) {
        if (!dq.empty() && dq.front() <= i - k) dq.pop_front();         // left the window
        while (!dq.empty() && nums[dq.back()] <= nums[i]) dq.pop_back(); // can never be max now
        dq.push_back(i);
        if (i >= k - 1) res.push_back(nums[dq.front()]);
    }
    return res;
}

string str(const vector<int>& v) {
    string s = "[";
    for (size_t i = 0; i < v.size(); i++) s += to_string(v[i]) + (i + 1 < v.size() ? ", " : "");
    return s + "]";
}

int main() {
    vector<tuple<vector<int>, int, vector<int>>> tests = {
        {{1, 3, -1, -3, 5, 3, 6, 7}, 3, {3, 3, 5, 5, 6, 7}},
        {{1}, 1, {1}},
        {{9, 8, 7, 6}, 2, {9, 8, 7}},
    };
    for (auto& [nums, k, expected] : tests)
        cout << "expected " << str(expected) << " vs got " << str(maxSlidingWindow(nums, k)) << '\n';
    return 0;
}
