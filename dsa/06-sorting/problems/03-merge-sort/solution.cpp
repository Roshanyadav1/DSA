// Problem: Merge Sort (LeetCode 912 - Sort an Array)
// Approach: Divide and conquer - sort both halves recursively, then merge them with a
//           shared temporary buffer. '<=' in the merge keeps the sort stable.
// Time: O(n log n) in all cases   Space: O(n) buffer + O(log n) recursion
#include <bits/stdc++.h>
using namespace std;

class Solution {
    vector<int> tmp;   // shared buffer, allocated once

    void mergeSort(vector<int>& a, int lo, int hi) {
        if (lo >= hi) return;                     // 0 or 1 element: already sorted
        int mid = lo + (hi - lo) / 2;
        mergeSort(a, lo, mid);                    // sort left half  [lo, mid]
        mergeSort(a, mid + 1, hi);                // sort right half [mid+1, hi]
        if (a[mid] <= a[mid + 1]) return;         // halves already in order -> skip merge
        merge(a, lo, mid, hi);
    }

    void merge(vector<int>& a, int lo, int mid, int hi) {
        int i = lo, j = mid + 1, k = lo;
        while (i <= mid && j <= hi)
            tmp[k++] = (a[i] <= a[j]) ? a[i++] : a[j++];   // take the smaller; left wins ties
        while (i <= mid) tmp[k++] = a[i++];       // leftovers from the left half
        while (j <= hi) tmp[k++] = a[j++];        // leftovers from the right half
        for (int t = lo; t <= hi; t++) a[t] = tmp[t];      // copy merged range back
    }

public:
    vector<int> sortArray(vector<int>& nums) {
        tmp.assign(nums.size(), 0);
        mergeSort(nums, 0, (int)nums.size() - 1);
        return nums;
    }
};

static void print(const vector<int>& v) {
    for (size_t i = 0; i < v.size(); i++) cout << v[i] << (i + 1 < v.size() ? " " : "");
    cout << "\n";
}

int main() {
    Solution sol;
    vector<vector<int>> tests = {{38, 27, 43, 3, 9, 82, 10}, {5, 1, 1, 2, 0, 0}, {5, 2, 3, 1}};
    // expected: 3 9 10 27 38 43 82 | 0 0 1 1 2 5 | 1 2 3 5
    for (auto& t : tests) print(sol.sortArray(t));
    return 0;
}
