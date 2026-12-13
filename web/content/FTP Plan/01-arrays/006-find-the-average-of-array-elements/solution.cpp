// #6 Find the average of array elements
// Approach: sum in long long, then cast to double BEFORE dividing (avoid integer division).
// Time: O(n)   Space: O(1)
#include <bits/stdc++.h>
using namespace std;

double average(const vector<int>& arr) {
    if (arr.empty()) return 0.0;          // define the empty case instead of dividing by zero
    long long sum = 0;
    for (int x : arr) sum += x;
    return (double)sum / arr.size();      // cast first: 10 / 4 would be 2 in integer math
}

int main() {
    vector<pair<vector<int>, double>> tests = {
        {{1, 2, 3, 4}, 2.5},
        {{10, 20, 30}, 20.0},
        {{-1, 2}, 0.5},
    };
    for (auto& [arr, expected] : tests)
        cout << "expected " << expected << " vs got " << average(arr) << '\n';
}
