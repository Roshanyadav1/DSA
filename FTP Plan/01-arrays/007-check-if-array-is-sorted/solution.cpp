// #7 Check if array is sorted
// Approach: compare each adjacent pair; the first descent means "not sorted".
// Time: O(n)   Space: O(1)
#include <bits/stdc++.h>
using namespace std;

bool isSorted(const vector<int>& arr) {
    for (size_t i = 1; i < arr.size(); i++)   // starts at 1 so arr[i-1] is valid
        if (arr[i] < arr[i - 1]) return false;
    return true;                              // empty / single element counts as sorted
}

int main() {
    vector<pair<vector<int>, bool>> tests = {
        {{1, 2, 2, 5, 8}, true},
        {{1, 3, 2, 4}, false},
        {{5}, true},
        {{}, true},
    };
    cout << boolalpha;
    for (auto& [arr, expected] : tests)
        cout << "expected " << expected << " vs got " << isSorted(arr) << '\n';
}
