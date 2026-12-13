// Problem: Maximum Sum Subarray of Size K
// Approach: Fixed-size sliding window - add the entering element, subtract the leaving one.
// Time: O(n)   Space: O(1)
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    long long maxSubarraySum(const vector<int>& arr, int k) {
        int n = arr.size();
        long long windowSum = 0;          // sum of the current window
        long long best = LLONG_MIN;       // works even if all numbers are negative
        for (int right = 0; right < n; right++) {
            windowSum += arr[right];      // arr[right] enters the window
            if (right >= k - 1) {         // window [right-k+1, right] has exactly k elements
                best = max(best, windowSum);
                windowSum -= arr[right - k + 1];  // leftmost element leaves before next step
            }
        }
        return best;
    }
};

int main() {
    Solution sol;
    vector<pair<vector<int>, int>> tests = {
        {{100, 200, 300, 400}, 2},   // expected 700
        {{2, 1, 5, 1, 3, 2}, 3},     // expected 9
        {{1, -2, 3, -1, 2}, 2},      // expected 2
    };
    for (auto& [arr, k] : tests) {
        cout << "k = " << k << " -> max sum = " << sol.maxSubarraySum(arr, k) << "\n";
    }
    return 0;
}
