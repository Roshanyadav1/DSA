// #34 Kth largest element
// Approach: min-heap holding the k largest values seen so far; its top is the k-th largest.
// Time: O(n log k)   Space: O(k)
#include <bits/stdc++.h>
using namespace std;

int findKthLargest(const vector<int>& nums, int k) {
    priority_queue<int, vector<int>, greater<int>> pq; // min-heap
    for (int x : nums) {
        pq.push(x);
        if ((int)pq.size() > k) pq.pop();               // drop the smallest: it is not in the top k
    }
    return pq.top();
}

int main() {
    vector<tuple<vector<int>, int, int>> tests = {
        {{3, 2, 1, 5, 6, 4}, 2, 5},
        {{3, 2, 3, 1, 2, 4, 5, 5, 6}, 4, 4},
        {{7}, 1, 7},
    };
    for (auto& [nums, k, expected] : tests)
        cout << "expected " << expected << " vs got " << findKthLargest(nums, k) << '\n';
    return 0;
}
