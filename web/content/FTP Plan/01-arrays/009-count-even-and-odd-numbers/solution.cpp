// #9 Count even and odd numbers
// Approach: one pass, check the lowest bit (x & 1); odd = n - even.
// Time: O(n)   Space: O(1)
#include <bits/stdc++.h>
using namespace std;

pair<int, int> countEvenOdd(const vector<int>& arr) {
    int even = 0;
    for (int x : arr)
        if ((x & 1) == 0) even++;         // & 1 is safe for negatives; x % 2 == 1 is not
    return {even, (int)arr.size() - even};
}

int main() {
    vector<pair<vector<int>, pair<int, int>>> tests = {
        {{2, 3, 4, 5, 6}, {3, 2}},
        {{-3, -2, 0, 7}, {2, 2}},
        {{}, {0, 0}},
    };
    for (auto& [arr, expected] : tests) {
        auto [e, o] = countEvenOdd(arr);
        cout << "expected even=" << expected.first << " odd=" << expected.second
             << " vs got even=" << e << " odd=" << o << '\n';
    }
}
