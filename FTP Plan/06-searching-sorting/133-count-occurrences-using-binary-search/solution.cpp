// #133 Count occurrences using binary search
// Approach: count = upperBound(x) - lowerBound(x), both found with half-open binary search.
// Time: O(log n)   Space: O(1)
#include <bits/stdc++.h>
using namespace std;

// First index i with arr[i] >= x (or n). If strict, first index with arr[i] > x.
int bound(const vector<int>& arr, int x, bool strict) {
    int lo = 0, hi = (int)arr.size();      // answer lies in [lo, hi]
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        bool goRight = strict ? arr[mid] <= x : arr[mid] < x;
        if (goRight) lo = mid + 1;         // mid is too small to be the answer
        else hi = mid;                     // mid could be the answer
    }
    return lo;
}

int countOccurrences(const vector<int>& arr, int x) {
    return bound(arr, x, true) - bound(arr, x, false);
}

int main() {
    vector<int> arr = {1, 1, 2, 2, 2, 2, 3};
    cout << "x=2: expected 4 vs got " << countOccurrences(arr, 2) << "\n";
    cout << "x=4: expected 0 vs got " << countOccurrences(arr, 4) << "\n";
    cout << "x=1: expected 2 vs got " << countOccurrences(arr, 1) << "\n";
    return 0;
}
