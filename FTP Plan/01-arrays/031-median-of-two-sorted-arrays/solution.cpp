// #31 Median of two sorted arrays
// Approach: binary search on how many elements the left half takes from the shorter array.
//           A cut (i from A, j = half - i from B) is valid when A[i-1] <= B[j] and B[j-1] <= A[i].
// Time: O(log(min(m, n)))   Space: O(1)
#include <bits/stdc++.h>
using namespace std;

double findMedianSortedArrays(const vector<int>& a, const vector<int>& b) {
    if (a.size() > b.size()) return findMedianSortedArrays(b, a); // search the shorter array
    int m = a.size(), n = b.size();
    int half = (m + n + 1) / 2;          // left half gets the extra element when total is odd
    int lo = 0, hi = m;
    while (lo <= hi) {
        int i = (lo + hi) / 2;           // elements taken from a
        int j = half - i;                // elements taken from b
        long long al = (i == 0) ? LLONG_MIN : a[i - 1];
        long long ar = (i == m) ? LLONG_MAX : a[i];
        long long bl = (j == 0) ? LLONG_MIN : b[j - 1];
        long long br = (j == n) ? LLONG_MAX : b[j];
        if (al > br) hi = i - 1;         // took too many from a
        else if (bl > ar) lo = i + 1;    // took too few from a
        else {
            if ((m + n) % 2 == 1) return (double)max(al, bl);
            return (max(al, bl) + min(ar, br)) / 2.0;
        }
    }
    return 0.0; // unreachable for sorted input
}

int main() {
    vector<tuple<vector<int>, vector<int>, double>> tests = {
        {{1, 3}, {2}, 2.0},
        {{1, 2}, {3, 4}, 2.5},
        {{}, {5}, 5.0},
        {{1, 2, 3}, {10, 20, 30, 40}, 10.0},
    };
    for (auto& [a, b, expected] : tests) {
        cout << "expected " << expected << " vs got " << findMedianSortedArrays(a, b) << '\n';
    }
    return 0;
}
