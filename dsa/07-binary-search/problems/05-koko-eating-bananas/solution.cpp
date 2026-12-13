// Problem: Koko Eating Bananas (LeetCode 875)
// Approach: Binary search on the answer (speed k). hours(k) = sum(ceil(p/k)) is
//           non-increasing in k, so find the first k with hours(k) <= h.
// Time: O(n log(max pile))   Space: O(1)
#include <bits/stdc++.h>
using namespace std;

class Solution {
    // Total hours needed at speed k (long long: can exceed 2^31 when k is small).
    long long hoursNeeded(const vector<int>& piles, int k) {
        long long hours = 0;
        for (int p : piles) hours += (p + (long long)k - 1) / k;   // ceil(p / k)
        return hours;
    }

public:
    int minEatingSpeed(const vector<int>& piles, int h) {
        int lo = 1;                                          // slowest possible speed
        int hi = *max_element(piles.begin(), piles.end());   // always feasible (h >= n)
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (hoursNeeded(piles, mid) <= h)
                hi = mid;          // mid works -> answer is mid or smaller
            else
                lo = mid + 1;      // too slow -> need a bigger speed
        }
        return lo;
    }
};

int main() {
    Solution sol;
    cout << sol.minEatingSpeed({3, 6, 7, 11}, 8) << "\n";          // expected 4
    cout << sol.minEatingSpeed({30, 11, 23, 4, 20}, 5) << "\n";    // expected 30
    cout << sol.minEatingSpeed({30, 11, 23, 4, 20}, 6) << "\n";    // expected 23
    return 0;
}
