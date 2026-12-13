// #30 Maximum index difference
// Approach: Prefix minimums (best left ends) and suffix maximums (best right ends), then a
//           two-pointer sweep: extend j while LMin[i] <= RMax[j], else advance i.
// Time    : O(n)
// Space   : O(n)
#include <bits/stdc++.h>
using namespace std;

int maxIndexDiff(const vector<int>& a) {
    int n = a.size();
    if (n == 0) return 0;
    vector<int> lmin(n), rmax(n);
    lmin[0] = a[0];
    for (int i = 1; i < n; i++) lmin[i] = min(lmin[i - 1], a[i]);
    rmax[n - 1] = a[n - 1];
    for (int j = n - 2; j >= 0; j--) rmax[j] = max(rmax[j + 1], a[j]);

    int i = 0, j = 0, best = 0;
    while (i < n && j < n) {
        if (lmin[i] <= rmax[j]) {      // some a[x <= i] <= some a[y >= j]: span is valid
            best = max(best, j - i);
            j++;                       // try to stretch further right
        } else {
            i++;                       // left value too large, look for a smaller minimum
        }
    }
    return best;
}

int main() {
    vector<pair<vector<int>, int>> tests = {
        {{34, 8, 10, 3, 2, 80, 30, 33, 1}, 6},
        {{9, 2, 1}, 0},
        {{1, 2, 3, 4}, 3},
        {{6, 0, 8, 2, 1, 5}, 4},
    };
    for (auto& [a, expected] : tests)
        cout << "expected " << expected << " vs got " << maxIndexDiff(a) << '\n';
}
