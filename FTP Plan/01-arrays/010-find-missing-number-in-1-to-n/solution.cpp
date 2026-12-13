// #10 Find missing number in 1 to n
// Approach: expected sum n(n+1)/2 minus the actual sum (long long). XOR variant shown too.
// Time: O(n)   Space: O(1)
#include <bits/stdc++.h>
using namespace std;

int missingNumber(int n, const vector<int>& arr) {
    long long expected = 1LL * n * (n + 1) / 2;   // 1LL forces 64-bit math before multiplying
    long long actual = 0;
    for (int x : arr) actual += x;
    return (int)(expected - actual);
}

// Overflow-free alternative: pairs cancel under XOR, only the missing value survives.
int missingNumberXor(int n, const vector<int>& arr) {
    int x = 0;
    for (int i = 1; i <= n; i++) x ^= i;
    for (int v : arr) x ^= v;
    return x;
}

int main() {
    vector<tuple<int, vector<int>, int>> tests = {
        {5, {1, 2, 4, 5}, 3},
        {2, {1}, 2},
        {3, {2, 3}, 1},
    };
    for (auto& [n, arr, expected] : tests)
        cout << "expected " << expected << " vs got " << missingNumber(n, arr)
             << " (xor: " << missingNumberXor(n, arr) << ")\n";
}
