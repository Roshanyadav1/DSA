// #13 Find majority element (n/2 times)
// Approach: Boyer-Moore voting picks a candidate, then a second pass verifies it.
// Time: O(n)   Space: O(1)
#include <bits/stdc++.h>
using namespace std;

int majorityElement(const vector<int>& nums) {
    int candidate = 0, count = 0;
    for (int x : nums) {
        if (count == 0) candidate = x;        // previous votes all cancelled, start fresh
        count += (x == candidate) ? 1 : -1;
    }
    // verify: the candidate is only a majority if it really appears > n/2 times
    int freq = count_if(nums.begin(), nums.end(), [&](int x) { return x == candidate; });
    return freq > (int)nums.size() / 2 ? candidate : -1;
}

int main() {
    vector<pair<vector<int>, int>> tests = {
        {{2, 2, 1, 1, 1, 2, 2}, 2},
        {{3, 2, 3}, 3},
        {{1, 2, 3}, -1},
        {{7}, 7},
    };
    for (auto& [nums, expected] : tests)
        cout << "expected " << expected << " vs got " << majorityElement(nums) << '\n';
}
