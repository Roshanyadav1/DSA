// #148 Maximum number of pages allocation
// Approach: maximize the minimum pages per student. Binary search x in [1, sum/k]; greedily cut
//           a group as soon as its sum reaches x. If >= k groups form, x is achievable.
// Time: O(n log(sum/k))   Space: O(1)
import java.util.Arrays;

public class Solution {
    // Number of contiguous groups with sum >= x that can be formed greedily.
    static int groupsWithAtLeast(int[] arr, long x) {
        int groups = 0;
        long cur = 0;
        for (int p : arr) {
            cur += p;
            if (cur >= x) {   // close this group as early as possible
                groups++;
                cur = 0;
            }
        }
        return groups;        // a leftover (< x) is merged into the last closed group
    }

    static long maxMinPages(int[] arr, int k) {
        long total = Arrays.stream(arr).asLongStream().sum();
        long lo = 1, hi = total / k, ans = 0;
        while (lo <= hi) {
            long mid = lo + (hi - lo) / 2;
            if (groupsWithAtLeast(arr, mid) >= k) {
                ans = mid;        // every student can get >= mid: try more
                lo = mid + 1;
            } else {
                hi = mid - 1;
            }
        }
        return ans;
    }

    public static void main(String[] args) {
        System.out.println("[12,34,67,90] k=2: expected 90 vs got " + maxMinPages(new int[] {12, 34, 67, 90}, 2));
        System.out.println("[1..9] k=6:        expected 6 vs got "
                + maxMinPages(new int[] {1, 2, 3, 4, 5, 6, 7, 8, 9}, 6));
        System.out.println("[5,3,8] k=3:       expected 3 vs got " + maxMinPages(new int[] {5, 3, 8}, 3));
    }
}
