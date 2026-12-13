// #35 Kth smallest element (Heap method)
// Approach: max-heap of size k keeps the k smallest values; its top is the k-th smallest.
// Time: O(n log k)   Space: O(k)
#include <bits/stdc++.h>
using namespace std;

int kthSmallest(const vector<int>& arr, int k) {
    priority_queue<int> pq;                   // max-heap
    for (int x : arr) {
        pq.push(x);
        if ((int)pq.size() > k) pq.pop();      // evict the largest: it is not among the k smallest
    }
    return pq.top();
}

int main() {
    vector<tuple<vector<int>, int, int>> tests = {
        {{7, 10, 4, 3, 20, 15}, 3, 7},
        {{7, 10, 4, 20, 15}, 4, 15},
        {{2, 2, 1}, 2, 2},
    };
    for (auto& [arr, k, expected] : tests)
        cout << "expected " << expected << " vs got " << kthSmallest(arr, k) << '\n';
    return 0;
}
