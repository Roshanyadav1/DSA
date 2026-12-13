// #146 Kth smallest element (Quickselect)
// Approach: Lomuto partition with a random pivot puts the pivot at its final index p. Keep only
//           the side that contains index k-1 (iterative, no recursion).
// Time: O(n) expected, O(n^2) worst   Space: O(1) (works on a copy of the input)
#include <bits/stdc++.h>
#include <random>
using namespace std;

mt19937 rng(2024);   // fixed seed -> reproducible runs

int partitionLomuto(vector<int>& a, int lo, int hi) {
    int r = uniform_int_distribution<int>(lo, hi)(rng);
    swap(a[r], a[hi]);                    // random pivot at the end
    int pivot = a[hi], i = lo;            // a[lo..i-1] < pivot
    for (int j = lo; j < hi; j++)
        if (a[j] < pivot) swap(a[i++], a[j]);
    swap(a[i], a[hi]);
    return i;                             // pivot's final sorted index
}

int kthSmallest(vector<int> a, int k) {   // by value: caller's array stays intact
    int lo = 0, hi = (int)a.size() - 1, target = k - 1;
    while (lo <= hi) {
        int p = partitionLomuto(a, lo, hi);
        if (p == target) return a[p];
        if (p < target) lo = p + 1;       // answer is right of the pivot
        else hi = p - 1;                  // answer is left of the pivot
    }
    return -1;                            // only if k is out of range
}

int main() {
    cout << "[7,10,4,3,20,15] k=3: expected 7 vs got " << kthSmallest({7, 10, 4, 3, 20, 15}, 3) << "\n";
    cout << "[7,10,4,20,15] k=4:   expected 15 vs got " << kthSmallest({7, 10, 4, 20, 15}, 4) << "\n";
    cout << "[5,5,5,1] k=2:        expected 5 vs got " << kthSmallest({5, 5, 5, 1}, 2) << "\n";
    return 0;
}
