// #28 Minimum swaps to sort array
// Approach: Sort (value, index) pairs to learn each element's target, then decompose the
//           permutation into cycles; a cycle of length L costs L - 1 swaps.
// Time    : O(n log n)
// Space   : O(n)
#include <bits/stdc++.h>
using namespace std;

int minSwaps(const vector<int>& a) {
    int n = a.size();
    vector<pair<int, int>> pos(n);
    for (int i = 0; i < n; i++) pos[i] = {a[i], i};
    sort(pos.begin(), pos.end());          // pos[i].second = where the element for slot i sits now

    vector<bool> visited(n, false);
    int swaps = 0;
    for (int i = 0; i < n; i++) {
        if (visited[i] || pos[i].second == i) continue;   // done, or already in place
        int len = 0, j = i;
        while (!visited[j]) {              // walk the cycle through target indices
            visited[j] = true;
            j = pos[j].second;
            len++;
        }
        swaps += len - 1;
    }
    return swaps;
}

int main() {
    vector<pair<vector<int>, int>> tests = {
        {{4, 3, 2, 1}, 2},
        {{1, 5, 4, 3, 2}, 2},
        {{2, 8, 5, 4}, 1},
        {{1, 2, 3}, 0},
    };
    for (auto& [a, expected] : tests)
        cout << "expected " << expected << " vs got " << minSwaps(a) << '\n';
}
