// #142 MergeSort implementation
// Approach: split in half, sort both halves recursively, merge them with two pointers into a
//           shared buffer. "<=" in the merge keeps equal elements in order (stable).
// Time: O(n log n) always   Space: O(n) buffer + O(log n) stack
#include <bits/stdc++.h>
using namespace std;

void mergeSort(vector<int>& a, vector<int>& tmp, int lo, int hi) {
    if (lo >= hi) return;
    int mid = lo + (hi - lo) / 2;
    mergeSort(a, tmp, lo, mid);
    mergeSort(a, tmp, mid + 1, hi);
    int i = lo, j = mid + 1, k = lo;
    while (i <= mid && j <= hi)
        tmp[k++] = (a[i] <= a[j]) ? a[i++] : a[j++];   // <= : take left on ties -> stable
    while (i <= mid) tmp[k++] = a[i++];                // leftovers from the left half
    while (j <= hi) tmp[k++] = a[j++];                 // leftovers from the right half
    for (int t = lo; t <= hi; t++) a[t] = tmp[t];
}

void sortArray(vector<int>& a) {
    vector<int> tmp(a.size());            // one buffer reused by every merge
    mergeSort(a, tmp, 0, (int)a.size() - 1);
}

string toStr(const vector<int>& v) {
    string s = "[";
    for (size_t i = 0; i < v.size(); i++) s += to_string(v[i]) + (i + 1 < v.size() ? "," : "");
    return s + "]";
}

int main() {
    vector<int> a = {38, 27, 43, 3, 9, 82, 10};
    sortArray(a);
    cout << "expected [3,9,10,27,38,43,82] vs got " << toStr(a) << "\n";

    vector<int> b = {5, 1, 1, 2, 0, 0};
    sortArray(b);
    cout << "expected [0,0,1,1,2,5] vs got " << toStr(b) << "\n";
    return 0;
}
