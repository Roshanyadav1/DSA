// #232 Minimum Platforms Problem
// Approach: Sort arrivals and departures separately and sweep with two pointers.
//           Arrival (arr[i] <= dep[j]) -> +1 platform, otherwise a departure -> -1.
//           The peak simultaneous count is the answer.
// Time    : O(n log n)
// Space   : O(1) extra (inputs are cloned here so the caller's arrays stay unchanged)
import java.util.Arrays;

public class Solution {
    static int findPlatform(int[] arrIn, int[] depIn) {
        int[] arr = arrIn.clone();
        int[] dep = depIn.clone();
        Arrays.sort(arr);
        Arrays.sort(dep);
        int n = arr.length, i = 0, j = 0;
        int cur = 0, best = 0;
        while (i < n) {
            if (arr[i] <= dep[j]) {          // next event is an arrival (ties: train still there)
                cur++;
                i++;
                best = Math.max(best, cur);
            } else {                         // earliest departure frees a platform
                cur--;
                j++;
            }
        }
        return best;
    }

    public static void main(String[] args) {
        System.out.println("expected 3 vs got "
                + findPlatform(new int[]{900, 940, 950, 1100, 1500, 1800}, new int[]{910, 1200, 1120, 1130, 1900, 2000}));
        System.out.println("expected 1 vs got " + findPlatform(new int[]{900, 1100, 1235}, new int[]{1000, 1200, 1240}));
        System.out.println("expected 2 vs got " + findPlatform(new int[]{900, 1000}, new int[]{1000, 1100}));   // touching
    }
}
