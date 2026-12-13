// #141 QuickSort implementation
// Approach: randomized pivot + Lomuto partition. The pivot lands at its final index; recurse
//           on both sides.
// Time: O(n log n) average, O(n^2) worst   Space: O(log n) average stack   Stable: no
#include <bits/stdc++.h>
#include <random>
using namespace std;

mt19937 rng(12345);   // fixed seed -> reproducible runs

int partitionLomuto(vector<int>& a, int lo, int hi) {
    int r = uniform_int_distribution<int>(lo, hi)(rng);
    swap(a[r], a[hi]);                     // random pivot moved to the end
    int pivot = a[hi], i = lo;             // invariant: a[lo..i-1] < pivot
    for (int j = lo; j < hi; j++)
        if (a[j] < pivot) swap(a[i++], a[j]);
    swap(a[i], a[hi]);                     // pivot goes to its final position
    return i;
}

void quickSort(vector<int>& a, int lo, int hi) {
    if (lo >= hi) return;                  // 0 or 1 element: already sorted
    int p = partitionLomuto(a, lo, hi);
    quickSort(a, lo, p - 1);               // p is final, so exclude it
    quickSort(a, p + 1, hi);
}

string toStr(const vector<int>& v) {
    string s = "[";
    for (size_t i = 0; i < v.size(); i++) s += to_string(v[i]) + (i + 1 < v.size() ? "," : "");
    return s + "]";
}

int main() {
    vector<int> a = {10, 80, 30, 90, 40, 50, 70};
    quickSort(a, 0, (int)a.size() - 1);
    cout << "expected [10,30,40,50,70,80,90] vs got " << toStr(a) << "\n";

    vector<int> b = {2, 2, 2, 1};
    quickSort(b, 0, (int)b.size() - 1);
    cout << "expected [1,2,2,2] vs got " << toStr(b) << "\n";
    return 0;
}
