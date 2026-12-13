// #210 Longest Increasing Subsequence
// Approach: dp[i] = 1 + max dp[j] (j < i, nums[j] < nums[i]); answer = max dp.
//   Memoization (index, prev), O(n^2) tabulation, and O(n log n) tails + lower_bound.
// Time: O(n^2) DP, O(n log n) tails   Space: O(n) (memo O(n^2))
import java.util.Arrays;

public class Solution {
    // f(i, prev): LIS from index i when the last taken index is prev (-1 = none)
    static int lisMemo(int i, int prev, int[] a, int[][] memo) {
        if (i == a.length) return 0;
        if (memo[i][prev + 1] != -1) return memo[i][prev + 1];   // shift prev by 1 so -1 fits
        int res = lisMemo(i + 1, prev, a, memo);                 // skip a[i]
        if (prev == -1 || a[i] > a[prev]) res = Math.max(res, 1 + lisMemo(i + 1, i, a, memo)); // take
        return memo[i][prev + 1] = res;
    }

    static int lisTab(int[] a) {
        int n = a.length, best = 0;
        int[] dp = new int[n];
        Arrays.fill(dp, 1);                                      // each element alone
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < i; j++)
                if (a[j] < a[i]) dp[i] = Math.max(dp[i], dp[j] + 1); // extend LIS ending at j
            best = Math.max(best, dp[i]);
        }
        return best;
    }

    static int lisFast(int[] a) {
        int[] tails = new int[a.length];                         // tails[k] = min tail of length k+1
        int size = 0;
        for (int x : a) {
            // lower_bound: first index in tails[0..size) with value >= x (strict increase)
            int lo = 0, hi = size;
            while (lo < hi) {
                int mid = (lo + hi) >>> 1;
                if (tails[mid] < x) lo = mid + 1;
                else hi = mid;
            }
            tails[lo] = x;
            if (lo == size) size++;                              // extended the longest subsequence
        }
        return size;
    }

    record T(int[] a, int expected) {}

    public static void main(String[] args) {
        T[] tests = {
            new T(new int[]{10, 9, 2, 5, 3, 7, 101, 18}, 4), new T(new int[]{7, 7, 7, 7}, 1),
            new T(new int[]{0, 1, 0, 3, 2, 3}, 4), new T(new int[]{5}, 1),
        };
        for (T t : tests) {
            int[][] memo = new int[t.a().length][t.a().length + 1];
            for (int[] row : memo) Arrays.fill(row, -1);
            System.out.println("expected " + t.expected() + " vs got memo=" + lisMemo(0, -1, t.a(), memo)
                    + " tab=" + lisTab(t.a()) + " fast=" + lisFast(t.a()));
        }
    }
}
