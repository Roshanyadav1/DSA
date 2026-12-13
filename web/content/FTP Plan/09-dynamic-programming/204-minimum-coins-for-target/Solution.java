// #204 Minimum Coins for Target
// Approach: unbounded knapsack with min.
//   dp[t] = min over coins c <= t of dp[t-c] + 1, dp[0] = 0, INF = target + 1.
//   Memoization + tabulation.
// Time: O(target * n)   Space: O(target)
import java.util.Arrays;

public class Solution {
    static int minMemo(int t, int[] coins, int[] memo, int inf) {
        if (t == 0) return 0;
        if (memo[t] != -1) return memo[t];
        int best = inf;
        for (int c : coins)
            if (c <= t) best = Math.min(best, minMemo(t - c, coins, memo, inf) + 1); // c is the last coin
        return memo[t] = Math.min(best, inf);                  // clamp so INF stays INF
    }

    static int minTab(int[] coins, int target) {
        final int inf = target + 1;                            // more coins than could ever be needed
        int[] dp = new int[target + 1];
        Arrays.fill(dp, inf);
        dp[0] = 0;
        for (int t = 1; t <= target; t++)
            for (int c : coins)
                if (c <= t) dp[t] = Math.min(dp[t], dp[t - c] + 1);
        return dp[target] >= inf ? -1 : dp[target];
    }

    record T(int[] coins, int target, int expected) {}

    public static void main(String[] args) {
        T[] tests = {
            new T(new int[]{1, 2, 5}, 11, 3), new T(new int[]{2}, 3, -1),
            new T(new int[]{1}, 0, 0), new T(new int[]{1, 3, 4}, 6, 2)
        };
        for (T t : tests) {
            int inf = t.target() + 1;
            int[] memo = new int[t.target() + 1];
            Arrays.fill(memo, -1);
            int m = minMemo(t.target(), t.coins(), memo, inf);
            System.out.println("target=" + t.target() + "  expected " + t.expected()
                    + " vs got memo=" + (m >= inf ? -1 : m)
                    + " tab=" + minTab(t.coins(), t.target()));
        }
    }
}
