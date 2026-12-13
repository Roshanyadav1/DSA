// Problem: Bubble Sort
// Approach: Repeated adjacent swaps; after pass i the largest i elements are at the end.
//           Stop early when a pass makes no swaps.
// Time: O(n^2) worst/avg, O(n) best (already sorted)   Space: O(1)   Stable: yes
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    void bubbleSort(vector<int>& arr) {
        int n = arr.size();
        for (int pass = 0; pass < n - 1; pass++) {
            bool swapped = false;
            // The last `pass` elements are already in their final place -> skip them.
            for (int j = 0; j < n - 1 - pass; j++) {
                if (arr[j] > arr[j + 1]) {        // strict '>' keeps equal elements in order (stable)
                    swap(arr[j], arr[j + 1]);
                    swapped = true;
                }
            }
            if (!swapped) break;                  // no swaps -> already sorted
        }
    }
};

static void print(const vector<int>& v) {
    for (size_t i = 0; i < v.size(); i++) cout << v[i] << (i + 1 < v.size() ? " " : "");
    cout << "\n";
}

int main() {
    Solution sol;
    vector<vector<int>> tests = {{5, 1, 4, 2, 8}, {1, 2, 3, 4, 5}, {3, -1, 3, 0}};
    // expected: 1 2 4 5 8 | 1 2 3 4 5 | -1 0 3 3
    for (auto& t : tests) {
        sol.bubbleSort(t);
        print(t);
    }
    return 0;
}
