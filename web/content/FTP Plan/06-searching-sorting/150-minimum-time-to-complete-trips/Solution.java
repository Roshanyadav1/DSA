// #150 Minimum time to complete trips
// Approach: binary search on time t in [1, min(time) * totalTrips]. trips(t) = sum(t / time[i])
//           is monotonic in t; find the smallest t with trips(t) >= totalTrips.
// Time: O(n log(min(time) * totalTrips))   Space: O(1)
import java.util.Arrays;

public class Solution {
    static boolean enoughTrips(int[] time, long t, long totalTrips) {
        long trips = 0;
        for (int x : time) {
            trips += t / x;                        // trips bus x finishes by time t
            if (trips >= totalTrips) return true;  // stop early: avoids overflow
        }
        return false;
    }

    static long minimumTime(int[] time, int totalTrips) {
        long lo = 1;
        long hi = (long) Arrays.stream(time).min().getAsInt() * totalTrips;  // surely enough
        long ans = hi;
        while (lo <= hi) {
            long mid = lo + (hi - lo) / 2;
            if (enoughTrips(time, mid, totalTrips)) {
                ans = mid;        // feasible: try less time
                hi = mid - 1;
            } else {
                lo = mid + 1;
            }
        }
        return ans;
    }

    public static void main(String[] args) {
        System.out.println("[1,2,3] trips=5:    expected 3 vs got " + minimumTime(new int[] {1, 2, 3}, 5));
        System.out.println("[2] trips=1:        expected 2 vs got " + minimumTime(new int[] {2}, 1));
        System.out.println("[10000000] x 1e7:   expected 100000000000000 vs got "
                + minimumTime(new int[] {10000000}, 10000000));
    }
}
