// #2 Find the smallest element in an array
// Approach: single pass, keep a running minimum initialised to arr[0].
// Time: O(n)   Space: O(1)
#include <bits/stdc++.h>
using namespace std;

int findSmallest(const vector<int>& arr) {
    int mn = arr[0];                      // start from a real element, not 0 (handles all-positive)
    for (size_t i = 1; i < arr.size(); i++)
        if (arr[i] < mn) mn = arr[i];
    return mn;
}

int main() {
    vector<pair<vector<int>, int>> tests = {
        {{12, 4, 19, 1, 8}, 1},
        {{7, 7, 7}, 7},
        {{-3, 5, -10, 2}, -10},
    };
    for (auto& [arr, expected] : tests)
        cout << "expected " << expected << " vs got " << findSmallest(arr) << '\n';
}
