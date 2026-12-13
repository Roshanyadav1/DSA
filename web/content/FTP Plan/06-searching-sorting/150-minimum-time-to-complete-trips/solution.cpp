// #150 Minimum time to complete trips
// Approach: binary search on time t in [1, min(time) * totalTrips]. trips(t) = sum(t / time[i])
//           is monotonic in t; find the smallest t with trips(t) >= totalTrips.
// Time: O(n log(min(time) * totalTrips))   Space: O(1)
#include <bits/stdc++.h>
using namespace std;

bool enoughTrips(const vector<int>& time, long long t, long long totalTrips) {
    long long trips = 0;
    for (int x : time) {
        trips += t / x;                        // trips bus x finishes by time t
        if (trips >= totalTrips) return true;  // stop early: avoids overflow
    }
    return false;
}

long long minimumTime(const vector<int>& time, int totalTrips) {
    long long lo = 1;
    long long hi = (long long)*min_element(time.begin(), time.end()) * totalTrips;  // surely enough
    long long ans = hi;
    while (lo <= hi) {
        long long mid = lo + (hi - lo) / 2;
        if (enoughTrips(time, mid, totalTrips)) {
            ans = mid;        // feasible: try less time
            hi = mid - 1;
        } else {
            lo = mid + 1;
        }
    }
    return ans;
}

int main() {
    cout << "[1,2,3] trips=5:    expected 3 vs got " << minimumTime({1, 2, 3}, 5) << "\n";
    cout << "[2] trips=1:        expected 2 vs got " << minimumTime({2}, 1) << "\n";
    cout << "[10000000] x 1e7:   expected 100000000000000 vs got "
         << minimumTime({10000000}, 10000000) << "\n";
    return 0;
}
