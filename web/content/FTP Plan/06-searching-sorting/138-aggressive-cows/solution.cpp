// #138 Aggressive cows (binary search on answer)
// Approach: sort stalls; binary search the gap d. Feasibility is a greedy left-to-right
//           placement: place a cow whenever the stall is >= d past the previous cow.
// Time: O(n log n + n log R), R = max - min   Space: O(1) extra
#include <bits/stdc++.h>
using namespace std;

// Can k cows be placed so every adjacent pair is at least d apart?
bool canPlace(const vector<int>& stalls, int k, int d) {
    int count = 1, last = stalls[0];              // first cow always in the first stall
    for (size_t i = 1; i < stalls.size(); i++) {
        if (stalls[i] - last >= d) {              // far enough: place the next cow here
            count++;
            last = stalls[i];
            if (count >= k) return true;
        }
    }
    return count >= k;
}

int aggressiveCows(vector<int> stalls, int k) {
    sort(stalls.begin(), stalls.end());
    int lo = 1, hi = stalls.back() - stalls.front(), ans = 0;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (canPlace(stalls, k, mid)) {
            ans = mid;          // feasible: try a bigger gap
            lo = mid + 1;
        } else {
            hi = mid - 1;       // too greedy: shrink the gap
        }
    }
    return ans;
}

int main() {
    cout << "[1,2,8,4,9] k=3:  expected 3 vs got " << aggressiveCows({1, 2, 8, 4, 9}, 3) << "\n";
    cout << "[10,1,2,7,5] k=3: expected 4 vs got " << aggressiveCows({10, 1, 2, 7, 5}, 3) << "\n";
    cout << "[1,5] k=2:        expected 4 vs got " << aggressiveCows({1, 5}, 2) << "\n";
    return 0;
}
