// #203 Coin Change Problem (number of combinations, unlimited coins)
// Approach: unbounded-knapsack counting.
//   dp[i][a] = dp[i-1][a] + dp[i][a-c]; dp[*][0] = 1.
//   Memoization + 1D tabulation (coins outer, amount ascending => combinations).
// Time: O(n * amount)   Space: O(amount) tabulation, O(n * amount) memo
import java.util.Arrays;

public class Solution {
    // Memo: f(i, a) = ways to make a using coins[i..n-1]
    static long countMemo(int i, int a, int[] coins, long[][] memo) {
        if (a == 0) return 1;                                  // found one combination
        if (i == coins.length) return 0;                       // no coins left
        if (memo[i][a] != -1) return memo[i][a];
        long res = countMemo(i + 1, a, coins, memo);           // skip coin i forever
        if (coins[i] <= a) res += countMemo(i, a - coins[i], coins, memo); // use it, stay on i
        return memo[i][a] = res;
    }

    static long countTab(int[] coins, int amount) {
        long[] dp = new long[amount + 1];
        dp[0] = 1;                                             // empty combination
        for (int c : coins)                                    // coins outer => no permutations
            for (int a = c; a <= amount; a++)                  // ascending => coin reusable
                dp[a] += dp[a - c];
        return dp[amount];
    }

    // One test case
    record T(int[] coins, int amount, long expected) {}

    public static void main(String[] args) {
        T[] tests = {
            new T(new int[]{1, 2, 5}, 5, 4), new T(new int[]{2}, 3, 0),
            new T(new int[]{10}, 10, 1), new T(new int[]{1, 2, 3}, 0, 1)
        };
        for (T t : tests) {
            long[][] memo = new long[t.coins().length][t.amount() + 1];
            for (long[] row : memo) Arrays.fill(row, -1);
            System.out.println("amount=" + t.amount() + "  expected " + t.expected()
                    + " vs got memo=" + countMemo(0, t.amount(), t.coins(), memo)
                    + " tab=" + countTab(t.coins(), t.amount()));
        }
    }
}
