// #140 Painter's partition problem
// Approach: binary search the finishing time T in [max(boards), sum(boards)]; greedily count
//           painters needed so no one exceeds T. Smallest T needing <= k painters is the answer.
// Time: O(n log(sum))   Space: O(1)
#include <bits/stdc++.h>
using namespace std;

int paintersNeeded(const vector<int>& boards, long long T) {
    int painters = 1;
    long long load = 0;
    for (int b : boards) {
        if (load + b > T) {   // current painter would exceed T: hand off to a new painter
            painters++;
            load = b;
        } else {
            load += b;
        }
    }
    return painters;
}

long long minTime(const vector<int>& boards, int k) {
    long long lo = *max_element(boards.begin(), boards.end());
    long long hi = accumulate(boards.begin(), boards.end(), 0LL);
    long long ans = hi;
    while (lo <= hi) {
        long long mid = lo + (hi - lo) / 2;
        if (paintersNeeded(boards, mid) <= k) {
            ans = mid;          // achievable: try finishing sooner
            hi = mid - 1;
        } else {
            lo = mid + 1;
        }
    }
    return ans;
}

int main() {
    cout << "[5,10,30,20,15] k=3: expected 35 vs got " << minTime({5, 10, 30, 20, 15}, 3) << "\n";
    cout << "[10,20,30,40] k=2:   expected 60 vs got " << minTime({10, 20, 30, 40}, 2) << "\n";
    cout << "[10,20] k=5:         expected 20 vs got " << minTime({10, 20}, 5) << "\n";
    return 0;
}
