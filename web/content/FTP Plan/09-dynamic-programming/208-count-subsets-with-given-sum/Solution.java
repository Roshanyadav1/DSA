// #208 Count Subsets with Given Sum
// Approach: counting 0/1 knapsack.
//   dp[i][s] = dp[i-1][s] + dp[i-1][s - a[i-1]], only dp[0][0] = 1 (handles zeros).
//   Memoization + 1D tabulation (s descending down to x inclusive). Mod 1e9+7.
// Time: O(n * target)   Space: O(target) tabulation, O(n * target) memo
import java.util.Arrays;

public class Solution {
    static final int MOD = 1_000_000_007;

    static long countMemo(int i, int s, int[] a, long[][] memo) {
        if (i == a.length) return s == 0 ? 1 : 0;                 // used all elements: valid iff sum hit
        if (memo[i][s] != -1) return memo[i][s];
        long res = countMemo(i + 1, s, a, memo);                  // skip a[i]
        if (a[i] <= s) res = (res + countMemo(i + 1, s - a[i], a, memo)) % MOD; // take a[i]
        return memo[i][s] = res;
    }

    static long countTab(int[] a, int target) {
        long[] dp = new long[target + 1];
        dp[0] = 1;                                                // only the empty subset initially
        for (int x : a)
            for (int s = target; s >= x; s--)                     // includes s = 0 when x = 0 (doubles dp[0])
                dp[s] = (dp[s] + dp[s - x]) % MOD;
        return dp[target];
    }

    record T(int[] a, int target, long expected) {}

    public static void main(String[] args) {
        T[] tests = {
            new T(new int[]{1, 2, 3, 3}, 6, 3),
            new T(new int[]{0, 1}, 1, 2),
            new T(new int[]{0, 0, 1}, 1, 4),
            new T(new int[]{5, 2, 3, 10, 6, 8}, 10, 3),
            new T(new int[]{1, 1, 1}, 5, 0),
        };
        for (T t : tests) {
            long[][] memo = new long[t.a().length][t.target() + 1];
            for (long[] row : memo) Arrays.fill(row, -1);
            System.out.println("target=" + t.target() + "  expected " + t.expected()
                    + " vs got memo=" + countMemo(0, t.target(), t.a(), memo)
                    + " tab=" + countTab(t.a(), t.target()));
        }
    }
}
