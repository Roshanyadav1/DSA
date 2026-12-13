// #143 HeapSort implementation
// Approach: build a max-heap in place (bottom-up, O(n)), then repeatedly swap the root (max)
//           to the end of the shrinking heap and sift the new root down.
// Time: O(n log n) always   Space: O(1)   Stable: no
#include <bits/stdc++.h>
using namespace std;

// Sift a[i] down inside the heap a[0..size-1] (iterative, so no recursion stack).
void heapify(vector<int>& a, int size, int i) {
    while (true) {
        int largest = i, l = 2 * i + 1, r = 2 * i + 2;
        if (l < size && a[l] > a[largest]) largest = l;
        if (r < size && a[r] > a[largest]) largest = r;
        if (largest == i) return;          // heap property holds
        swap(a[i], a[largest]);
        i = largest;                       // continue sifting from the child
    }
}

void heapSort(vector<int>& a) {
    int n = a.size();
    for (int i = n / 2 - 1; i >= 0; i--) heapify(a, n, i);   // build max-heap
    for (int end = n - 1; end > 0; end--) {
        swap(a[0], a[end]);                // max goes to its final position
        heapify(a, end, 0);                // heap now has 'end' elements
    }
}

string toStr(const vector<int>& v) {
    string s = "[";
    for (size_t i = 0; i < v.size(); i++) s += to_string(v[i]) + (i + 1 < v.size() ? "," : "");
    return s + "]";
}

int main() {
    vector<int> a = {4, 10, 3, 5, 1};
    heapSort(a);
    cout << "expected [1,3,4,5,10] vs got " << toStr(a) << "\n";

    vector<int> b = {12, 11, 13, 5, 6, 7};
    heapSort(b);
    cout << "expected [5,6,7,11,12,13] vs got " << toStr(b) << "\n";
    return 0;
}
