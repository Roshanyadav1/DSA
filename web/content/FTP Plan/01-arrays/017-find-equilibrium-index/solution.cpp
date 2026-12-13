// #17 Find equilibrium index
// Approach: total sum plus a running left sum; right sum = total - left - arr[i].
// Time: O(n)   Space: O(1)
#include <bits/stdc++.h>
using namespace std;

int equilibriumIndex(const vector<int>& arr) {
    long long total = accumulate(arr.begin(), arr.end(), 0LL), left = 0;
    for (int i = 0; i < (int)arr.size(); i++) {
        long long right = total - left - arr[i];  // arr[i] belongs to neither side
        if (left == right) return i;
        left += arr[i];
    }
    return -1;
}

int main() {
    vector<pair<vector<int>, int>> tests = {
        {{-7, 1, 5, 2, -4, 3, 0}, 3},
        {{1, 2, 3}, -1},
        {{1, 7, 3, 6, 5, 6}, 3},
        {{2, 1, -1}, 0},
    };
    for (auto& [arr, expected] : tests)
        cout << "expected " << expected << " vs got " << equilibriumIndex(arr) << '\n';
}
