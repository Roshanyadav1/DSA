// #1 Find the largest element in an array
// Approach: single pass, keep a running maximum initialised to arr[0].
// Time: O(n)   Space: O(1)
#include <bits/stdc++.h>
using namespace std;

int findLargest(const vector<int>& arr) {
    int mx = arr[0];                      // start from a real element, not 0 (handles negatives)
    for (size_t i = 1; i < arr.size(); i++)
        if (arr[i] > mx) mx = arr[i];
    return mx;
}

int main() {
    vector<pair<vector<int>, int>> tests = {
        {{3, 7, 2, 9, 4}, 9},
        {{-5, -2, -8}, -2},
        {{42}, 42},
    };
    for (auto& [arr, expected] : tests)
        cout << "expected " << expected << " vs got " << findLargest(arr) << '\n';
}
