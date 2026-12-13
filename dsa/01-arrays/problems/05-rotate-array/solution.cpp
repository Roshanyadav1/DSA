// Problem : Rotate Array (LeetCode 189)
// Approach: Three reversals: reverse all, reverse first k, reverse the rest.
// Time    : O(n)
// Space   : O(1)
#include <bits/stdc++.h>
using namespace std;

class Solution {
    // reverse nums[l..r] inclusive using two pointers
    void reverseRange(vector<int>& nums, int l, int r) {
        while (l < r) swap(nums[l++], nums[r--]);
    }
public:
    void rotate(vector<int>& nums, int k) {
        int n = nums.size();
        k %= n;                          // rotating by n is a no-op
        if (k == 0) return;
        reverseRange(nums, 0, n - 1);    // [A B]  -> [B' A']
        reverseRange(nums, 0, k - 1);    // B' -> B
        reverseRange(nums, k, n - 1);    // A' -> A   => [B A]
    }
};

void print(const vector<int>& v) {
    cout << '[';
    for (int i = 0; i < (int)v.size(); i++) cout << v[i] << (i + 1 < (int)v.size() ? ", " : "");
    cout << ']';
}

int main() {
    Solution sol;
    vector<tuple<vector<int>, int, vector<int>>> tests = {
        {{1, 2, 3, 4, 5, 6, 7}, 3, {5, 6, 7, 1, 2, 3, 4}},
        {{-1, -100, 3, 99}, 2, {3, 99, -1, -100}},
        {{1, 2}, 5, {2, 1}},
    };
    for (auto& [nums, k, expected] : tests) {
        sol.rotate(nums, k);
        cout << "k=" << k << " -> "; print(nums);
        cout << "  expected "; print(expected); cout << '\n';
    }
    return 0;
}
