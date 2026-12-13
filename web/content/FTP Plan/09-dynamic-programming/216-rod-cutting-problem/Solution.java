// #216 Rod Cutting Problem
// Approach: unbounded knapsack. dp[len] = max over first piece c of price[c-1] + dp[len-c],
//   dp[0] = 0. Memoization + tabulation (also prints the pieces).
// Time: O(n^2)   Space: O(n)
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

public class Solution {
    static int rodMemo(int len, int[] price, int[] memo) {
        if (len == 0) return 0;
        if (memo[len] != -1) return memo[len];
        int best = 0;
        for (int c = 1; c <= len; c++)                            // first piece has length c
            best = Math.max(best, price[c - 1] + rodMemo(len - c, price, memo));
        return memo[len] = best;
    }

    // Returns the best price; fills `pieces` with the piece lengths used
    static int rodTab(int[] price, List<Integer> pieces) {
        int n = price.length;
        int[] dp = new int[n + 1], firstCut = new int[n + 1];
        for (int len = 1; len <= n; len++)
            for (int c = 1; c <= len; c++)
                if (price[c - 1] + dp[len - c] > dp[len]) {
                    dp[len] = price[c - 1] + dp[len - c];
                    firstCut[len] = c;                            // remember the best first piece
                }
        for (int len = n; len > 0; len -= firstCut[len]) pieces.add(firstCut[len]);
        return dp[n];
    }

    record T(int[] price, int expected) {}

    public static void main(String[] args) {
        T[] tests = {
            new T(new int[]{1, 5, 8, 9, 10, 17, 17, 20}, 22), new T(new int[]{3, 5, 8, 9, 10, 17, 17, 20}, 24),
            new T(new int[]{2}, 2), new T(new int[]{1, 10, 30}, 30),
        };
        for (T t : tests) {
            int[] memo = new int[t.price().length + 1];
            Arrays.fill(memo, -1);
            List<Integer> pieces = new ArrayList<>();
            int tab = rodTab(t.price(), pieces);
            StringBuilder sb = new StringBuilder();
            sb.append("expected ").append(t.expected()).append(" vs got memo=")
              .append(rodMemo(t.price().length, t.price(), memo)).append(" tab=").append(tab)
              .append("  pieces:");
            for (int p : pieces) sb.append(" ").append(p);
            System.out.println(sb);
        }
    }
}
