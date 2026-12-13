// #33 Smallest subarray with sum greater than X
// Approach: variable sliding window (non-negative values): expand right, shrink left while sum > x.
// Time: O(n)   Space: O(1)
#include <bits/stdc++.h>
using namespace std;

int smallestSubWithSum(const vector<int>& arr, long long x) {
    int n = arr.size(), best = INT_MAX, left = 0;
    long long sum = 0;
    for (int right = 0; right < n; right++) {
        sum += arr[right];
        while (sum > x) {                     // window is valid: record, then try to shrink
            best = min(best, right - left + 1);
            sum -= arr[left++];
        }
    }
    return best == INT_MAX ? 0 : best;        // 0 means no such subarray
}

int main() {
    vector<tuple<vector<int>, long long, int>> tests = {
        {{1, 4, 45, 6, 0, 19}, 51, 3},
        {{1, 10, 5, 2, 7}, 9, 1},
        {{1, 2, 3}, 100, 0},
    };
    for (auto& [arr, x, expected] : tests)
        cout << "expected " << expected << " vs got " << smallestSubWithSum(arr, x) << '\n';
    return 0;
}
