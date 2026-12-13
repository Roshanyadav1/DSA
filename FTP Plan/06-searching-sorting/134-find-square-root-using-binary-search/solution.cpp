// #134 Find square root using binary search
// Approach: binary search on the answer r in [0, x] for the largest r with r*r <= x.
// Time: O(log x)   Space: O(1)
#include <bits/stdc++.h>
using namespace std;

int mySqrt(int x) {
    long long lo = 0, hi = x, ans = 0;
    while (lo <= hi) {
        long long mid = lo + (hi - lo) / 2;
        if (mid * mid <= x) {   // long long: mid*mid cannot overflow here
            ans = mid;          // mid works; try to find something bigger
            lo = mid + 1;
        } else {
            hi = mid - 1;       // mid is too large
        }
    }
    return (int)ans;
}

int main() {
    cout << "x=8:       expected 2 vs got " << mySqrt(8) << "\n";
    cout << "x=16:      expected 4 vs got " << mySqrt(16) << "\n";
    cout << "x=0:       expected 0 vs got " << mySqrt(0) << "\n";
    cout << "x=INT_MAX: expected 46340 vs got " << mySqrt(INT_MAX) << "\n";
    return 0;
}
