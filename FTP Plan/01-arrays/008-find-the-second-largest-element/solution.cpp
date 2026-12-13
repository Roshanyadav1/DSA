// #8 Find the second largest element
// Approach: one pass tracking the top two DISTINCT values (first > second).
// Time: O(n)   Space: O(1)
#include <bits/stdc++.h>
using namespace std;

int secondLargest(const vector<int>& arr) {
    long long first = LLONG_MIN, second = LLONG_MIN;   // sentinels below any int value
    for (int x : arr) {
        if (x > first) {
            second = first;               // old max is pushed down to second place
            first = x;
        } else if (x > second && x != first) {   // x != first keeps the answer distinct
            second = x;
        }
    }
    return second == LLONG_MIN ? -1 : (int)second;
}

int main() {
    vector<pair<vector<int>, int>> tests = {
        {{12, 35, 1, 10, 34, 1}, 34},
        {{10, 10, 10}, -1},
        {{5, 5, 3}, 3},
        {{-7, -3, -9}, -7},
    };
    for (auto& [arr, expected] : tests)
        cout << "expected " << expected << " vs got " << secondLargest(arr) << '\n';
}
