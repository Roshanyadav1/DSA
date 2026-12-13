// #138 Aggressive cows (binary search on answer)
// Approach: sort stalls; binary search the gap d. Feasibility is a greedy left-to-right
//           placement: place a cow whenever the stall is >= d past the previous cow.
// Time: O(n log n + n log R), R = max - min   Space: O(1) extra
import java.util.Arrays;

public class Solution {
    // Can k cows be placed so every adjacent pair is at least d apart?
    static boolean canPlace(int[] stalls, int k, int d) {
        int count = 1, last = stalls[0];              // first cow always in the first stall
        for (int i = 1; i < stalls.length; i++) {
            if (stalls[i] - last >= d) {              // far enough: place the next cow here
                count++;
                last = stalls[i];
                if (count >= k) return true;
            }
        }
        return count >= k;
    }

    static int aggressiveCows(int[] input, int k) {
        int[] stalls = input.clone();                 // sort a copy (C++ took it by value)
        Arrays.sort(stalls);
        int lo = 1, hi = stalls[stalls.length - 1] - stalls[0], ans = 0;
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

    public static void main(String[] args) {
        System.out.println("[1,2,8,4,9] k=3:  expected 3 vs got " + aggressiveCows(new int[] {1, 2, 8, 4, 9}, 3));
        System.out.println("[10,1,2,7,5] k=3: expected 4 vs got " + aggressiveCows(new int[] {10, 1, 2, 7, 5}, 3));
        System.out.println("[1,5] k=2:        expected 4 vs got " + aggressiveCows(new int[] {1, 5}, 2));
    }
}
