// #149 Search in infinite sorted array
// Approach: exponential search. Double hi until get(hi) >= target, then binary search [lo, hi].
//           Reads past the real end return INT_MAX, which behaves like "too big".
// Time: O(log p), p = target's position   Space: O(1)
#include <bits/stdc++.h>
using namespace std;

// Simulates an array of unknown size: we may only call get(i).
class ArrayReader {
    vector<int> data;
public:
    explicit ArrayReader(vector<int> d) : data(std::move(d)) {}
    int get(long long i) const { return i < (long long)data.size() ? data[i] : INT_MAX; }
};

long long searchInfinite(const ArrayReader& r, int target) {
    long long lo = 0, hi = 1;
    while (r.get(hi) < target) {   // expand window: [hi+1, 2*hi]
        lo = hi + 1;
        hi *= 2;
    }
    while (lo <= hi) {             // ordinary binary search on [lo, hi]
        long long mid = lo + (hi - lo) / 2;
        int v = r.get(mid);
        if (v == target) return mid;
        if (v < target) lo = mid + 1;
        else hi = mid - 1;
    }
    return -1;
}

int main() {
    ArrayReader r({3, 5, 7, 9, 10, 90, 100, 130, 140, 160, 170});
    cout << "target 10:  expected 4 vs got " << searchInfinite(r, 10) << "\n";
    cout << "target 11:  expected -1 vs got " << searchInfinite(r, 11) << "\n";
    cout << "target 170: expected 10 vs got " << searchInfinite(r, 170) << "\n";
    cout << "target 3:   expected 0 vs got " << searchInfinite(r, 3) << "\n";
    return 0;
}
