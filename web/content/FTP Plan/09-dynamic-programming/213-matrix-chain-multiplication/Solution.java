// #213 Matrix Chain Multiplication
// Approach: interval DP over the chain A_i..A_j (A_i is p[i-1] x p[i]).
//   dp[i][j] = min_k dp[i][k] + dp[k+1][j] + p[i-1]*p[k]*p[j], dp[i][i] = 0.
//   Fill by chain length. Memoization + tabulation; also prints the parenthesisation.
// Time: O(n^3)   Space: O(n^2)
import java.util.Arrays;

public class Solution {
    static long mcmMemo(int i, int j, int[] p, long[][] memo) {
        if (i == j) return 0;                                     // single matrix
        if (memo[i][j] != -1) return memo[i][j];
        long res = Long.MAX_VALUE;
        for (int k = i; k < j; k++)                               // last multiplication splits at k
            res = Math.min(res, mcmMemo(i, k, p, memo) + mcmMemo(k + 1, j, p, memo) + 1L * p[i - 1] * p[k] * p[j]);
        return memo[i][j] = res;
    }

    static String build(int i, int j, int[][] split) {
        if (i == j) return "A" + i;
        int k = split[i][j];
        return "(" + build(i, k, split) + "*" + build(k + 1, j, split) + ")";
    }

    // Holds {min cost, parenthesisation}
    record Result(long cost, String order) {}

    static Result mcmTab(int[] p) {
        int n = p.length - 1;                                     // number of matrices
        long[][] dp = new long[n + 1][n + 1];
        int[][] split = new int[n + 1][n + 1];
        for (int len = 2; len <= n; len++)                        // shorter chains first
            for (int i = 1; i + len - 1 <= n; i++) {
                int j = i + len - 1;
                dp[i][j] = Long.MAX_VALUE;
                for (int k = i; k < j; k++) {
                    long cost = dp[i][k] + dp[k + 1][j] + 1L * p[i - 1] * p[k] * p[j];
                    if (cost < dp[i][j]) { dp[i][j] = cost; split[i][j] = k; }
                }
            }
        return new Result(dp[1][n], build(1, n, split));
    }

    record T(int[] p, long expected) {}

    public static void main(String[] args) {
        T[] tests = {
            new T(new int[]{1, 2, 3, 4, 3}, 30), new T(new int[]{10, 20, 30}, 6000),
            new T(new int[]{40, 20, 30, 10, 30}, 26000), new T(new int[]{5, 7}, 0),
        };
        for (T t : tests) {
            int n = t.p().length - 1;
            long[][] memo = new long[n + 1][n + 1];
            for (long[] row : memo) Arrays.fill(row, -1);
            Result r = mcmTab(t.p());
            System.out.println("expected " + t.expected() + " vs got memo=" + mcmMemo(1, n, t.p(), memo)
                    + " tab=" + r.cost() + "  " + r.order());
        }
    }
}
