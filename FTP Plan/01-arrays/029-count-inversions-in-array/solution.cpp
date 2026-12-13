// #29 Count inversions in array
// Approach: Merge sort; while merging two sorted halves, when a right element wins, all
//           remaining left elements form inversions with it (add mid - i + 1).
// Time    : O(n log n)
// Space   : O(n)
#include <bits/stdc++.h>
using namespace std;

long long sortCount(vector<int>& a, vector<int>& tmp, int l, int r) {
    if (l >= r) return 0;
    int mid = l + (r - l) / 2;
    long long cnt = sortCount(a, tmp, l, mid) + sortCount(a, tmp, mid + 1, r);
    int i = l, j = mid + 1, k = l;
    while (i <= mid && j <= r) {
        if (a[i] <= a[j]) tmp[k++] = a[i++];   // equal values are NOT inversions
        else {
            cnt += mid - i + 1;                // a[i..mid] are all > a[j]
            tmp[k++] = a[j++];
        }
    }
    while (i <= mid) tmp[k++] = a[i++];
    while (j <= r) tmp[k++] = a[j++];
    for (int x = l; x <= r; x++) a[x] = tmp[x];
    return cnt;
}

long long countInversions(vector<int> a) {     // by value: sorting must not touch the caller's data
    if (a.empty()) return 0;
    vector<int> tmp(a.size());
    return sortCount(a, tmp, 0, (int)a.size() - 1);
}

int main() {
    vector<pair<vector<int>, long long>> tests = {
        {{2, 4, 1, 3, 5}, 3},
        {{5, 4, 3, 2, 1}, 10},
        {{1, 2, 3}, 0},
        {{2, 2, 1}, 2},
    };
    for (auto& [a, expected] : tests)
        cout << "expected " << expected << " vs got " << countInversions(a) << '\n';
}
