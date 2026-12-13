// #232 Minimum Platforms Problem
// Approach: Sort arrivals and departures separately and sweep with two pointers.
//           Arrival (arr[i] <= dep[j]) -> +1 platform, otherwise a departure -> -1.
//           The peak simultaneous count is the answer.
// Time    : O(n log n)
// Space   : O(1) extra (inputs are copied here so the caller's arrays stay unchanged)
#include <bits/stdc++.h>
using namespace std;

int findPlatform(vector<int> arr, vector<int> dep) {
    sort(arr.begin(), arr.end());
    sort(dep.begin(), dep.end());
    size_t n = arr.size(), i = 0, j = 0;
    int cur = 0, best = 0;
    while (i < n) {
        if (arr[i] <= dep[j]) {          // next event is an arrival (ties: train still there)
            cur++;
            i++;
            best = max(best, cur);
        } else {                         // earliest departure frees a platform
            cur--;
            j++;
        }
    }
    return best;
}

int main() {
    cout << "expected 3 vs got "
         << findPlatform({900, 940, 950, 1100, 1500, 1800}, {910, 1200, 1120, 1130, 1900, 2000}) << "\n";
    cout << "expected 1 vs got " << findPlatform({900, 1100, 1235}, {1000, 1200, 1240}) << "\n";
    cout << "expected 2 vs got " << findPlatform({900, 1000}, {1000, 1100}) << "\n";   // touching
    return 0;
}
