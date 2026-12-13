// #11 Rotate array by k steps
// Approach: three reversals. Reverse all, then reverse the first k, then reverse the rest.
// Time: O(n)   Space: O(1)
#include <bits/stdc++.h>
using namespace std;

void rotateRight(vector<int>& nums, int k) {
    int n = nums.size();
    if (n == 0) return;
    k %= n;                                   // rotating by n is a no-op
    reverse(nums.begin(), nums.end());        // [A B] -> [B' A']
    reverse(nums.begin(), nums.begin() + k);  // B' -> B
    reverse(nums.begin() + k, nums.end());    // A' -> A  => [B A]
}

string str(const vector<int>& v) {
    string s = "[";
    for (size_t i = 0; i < v.size(); i++) s += to_string(v[i]) + (i + 1 < v.size() ? "," : "");
    return s + "]";
}

int main() {
    vector<tuple<vector<int>, int, vector<int>>> tests = {
        {{1, 2, 3, 4, 5, 6, 7}, 3, {5, 6, 7, 1, 2, 3, 4}},
        {{1, 2}, 5, {2, 1}},
        {{-1, -100, 3, 99}, 2, {3, 99, -1, -100}},
    };
    for (auto& [nums, k, expected] : tests) {
        rotateRight(nums, k);
        cout << "expected " << str(expected) << " vs got " << str(nums) << '\n';
    }
}
