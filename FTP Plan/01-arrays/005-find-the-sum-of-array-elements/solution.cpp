// #5 Find the sum of array elements
// Approach: one pass with a long long accumulator (avoids 32-bit overflow).
// Time: O(n)   Space: O(1)
#include <bits/stdc++.h>
using namespace std;

long long arraySum(const vector<int>& arr) {
    long long sum = 0;                    // 64-bit: 3 * 1e9 would overflow an int
    for (int x : arr) sum += x;
    return sum;
}

int main() {
    vector<pair<vector<int>, long long>> tests = {
        {{3, 1, 4, 1, 5}, 14},
        {{1000000000, 1000000000, 1000000000}, 3000000000LL},
        {{}, 0},
        {{-4, 2, -1}, -3},
    };
    for (auto& [arr, expected] : tests)
        cout << "expected " << expected << " vs got " << arraySum(arr) << '\n';
}
