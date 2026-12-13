// #140 Painter's partition problem
// Approach: binary search the finishing time T in [max(boards), sum(boards)]; greedily count
//           painters needed so no one exceeds T. Smallest T needing <= k painters is the answer.
// Time: O(n log(sum))   Space: O(1)
import java.util.Arrays;

public class Solution {
    static int paintersNeeded(int[] boards, long T) {
        int painters = 1;
        long load = 0;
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

    static long minTime(int[] boards, int k) {
        long lo = Arrays.stream(boards).max().getAsInt();
        long hi = Arrays.stream(boards).asLongStream().sum();
        long ans = hi;
        while (lo <= hi) {
            long mid = lo + (hi - lo) / 2;
            if (paintersNeeded(boards, mid) <= k) {
                ans = mid;          // achievable: try finishing sooner
                hi = mid - 1;
            } else {
                lo = mid + 1;
            }
        }
        return ans;
    }

    public static void main(String[] args) {
        System.out.println("[5,10,30,20,15] k=3: expected 35 vs got " + minTime(new int[] {5, 10, 30, 20, 15}, 3));
        System.out.println("[10,20,30,40] k=2:   expected 60 vs got " + minTime(new int[] {10, 20, 30, 40}, 2));
        System.out.println("[10,20] k=5:         expected 20 vs got " + minTime(new int[] {10, 20}, 5));
    }
}
