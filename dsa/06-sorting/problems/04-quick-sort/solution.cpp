// Problem: Quick Sort
// Approach: Randomized pivot + Lomuto partition. The pivot lands at its final position;
//           recurse on the two sides. Recurse into the smaller side and loop on the larger
//           one so the stack depth is O(log n).
// Time: O(n log n) average, O(n^2) worst (very unlikely)   Space: O(log n)   Stable: no
#include <bits/stdc++.h>
#include <random>   // mt19937 (not always pulled in by bits/stdc++.h on macOS)
using namespace std;

class Solution {
    mt19937 rng{12345};   // fixed seed -> reproducible demo output

    // Places a random pivot at its final index and returns that index.
    int partition(vector<int>& a, int lo, int hi) {
        int r = uniform_int_distribution<int>(lo, hi)(rng);
        swap(a[r], a[hi]);                 // move the random pivot to the end
        int pivot = a[hi];
        int i = lo;                        // a[lo..i-1] < pivot
        for (int j = lo; j < hi; j++) {
            if (a[j] < pivot) swap(a[i++], a[j]);   // grow the "< pivot" zone
        }
        swap(a[i], a[hi]);                 // pivot goes right after the "< pivot" zone
        return i;
    }

    void quickSort(vector<int>& a, int lo, int hi) {
        while (lo < hi) {
            int p = partition(a, lo, hi);
            // Recurse on the smaller part, iterate on the larger -> O(log n) stack.
            if (p - lo < hi - p) {
                quickSort(a, lo, p - 1);
                lo = p + 1;
            } else {
                quickSort(a, p + 1, hi);
                hi = p - 1;
            }
        }
    }

public:
    void sort(vector<int>& arr) { quickSort(arr, 0, (int)arr.size() - 1); }
};

static void print(const vector<int>& v) {
    for (size_t i = 0; i < v.size(); i++) cout << v[i] << (i + 1 < v.size() ? " " : "");
    cout << "\n";
}

int main() {
    Solution sol;
    vector<vector<int>> tests = {{10, 80, 30, 90, 40, 50, 70}, {4, 1, 3, 9, 7}, {2, 2, 2, 1}};
    // expected: 10 30 40 50 70 80 90 | 1 3 4 7 9 | 1 2 2 2
    for (auto& t : tests) {
        sol.sort(t);
        print(t);
    }
    return 0;
}
