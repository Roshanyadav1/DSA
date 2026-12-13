// #136 Median of two sorted arrays
// Approach: binary search the cut position i in the smaller array; j = half - i in the other.
//           A cut is valid when aL <= bR and bL <= aR; the median comes from those 4 border values.
// Time: O(log(min(m, n)))   Space: O(1)
#include <bits/stdc++.h>
using namespace std;

double findMedian(const vector<int>& A, const vector<int>& B) {
    if (A.size() > B.size()) return findMedian(B, A);   // search over the smaller array
    int m = A.size(), n = B.size();
    int half = (m + n + 1) / 2;                          // left half gets the extra element
    int lo = 0, hi = m;
    while (lo <= hi) {
        int i = lo + (hi - lo) / 2;                      // take i from A
        int j = half - i;                                // and j from B
        int aL = (i == 0) ? INT_MIN : A[i - 1];
        int aR = (i == m) ? INT_MAX : A[i];
        int bL = (j == 0) ? INT_MIN : B[j - 1];
        int bR = (j == n) ? INT_MAX : B[j];
        if (aL <= bR && bL <= aR) {                      // correct partition
            if ((m + n) % 2 == 1) return max(aL, bL);
            return ((long long)max(aL, bL) + min(aR, bR)) / 2.0;
        }
        if (aL > bR) hi = i - 1;                         // too many taken from A
        else lo = i + 1;                                 // too few taken from A
    }
    return 0.0;  // unreachable for valid input
}

int main() {
    cout << fixed << setprecision(1);
    cout << "[1,3] [2]:     expected 2.0 vs got " << findMedian({1, 3}, {2}) << "\n";
    cout << "[1,2] [3,4]:   expected 2.5 vs got " << findMedian({1, 2}, {3, 4}) << "\n";
    cout << "[] [5]:        expected 5.0 vs got " << findMedian({}, {5}) << "\n";
    return 0;
}
