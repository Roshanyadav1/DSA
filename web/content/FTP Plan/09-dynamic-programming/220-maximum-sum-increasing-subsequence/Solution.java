// #220 Maximum Sum Increasing Subsequence
// Approach: LIS template with sums. dp[i] = arr[i] + max dp[j] (j < i, arr[j] < arr[i]);
//   answer = max dp. Memoization (index, prev) + tabulation with parent pointers.
// Time: O(n^2)   Space: O(n) (memo O(n^2))
import java.util.ArrayList;
import java.util.Arrays;
import java.util.Collections;
import java.util.List;

public class Solution {
    // f(i, prev): best sum from index i when the last taken index is prev (-1 = none)
    static long msisMemo(int i, int prev, int[] a, long[][] memo) {
        if (i == a.length) return 0;
        if (memo[i][prev + 1] != -1) return memo[i][prev + 1];
        long res = msisMemo(i + 1, prev, a, memo);                // skip a[i]
        if (prev == -1 || a[i] > a[prev]) res = Math.max(res, a[i] + msisMemo(i + 1, i, a, memo)); // take
        return memo[i][prev + 1] = res;
    }

    // Returns the max sum; fills `seq` with one optimal subsequence
    static long msisTab(int[] a, List<Integer> seq) {
        int n = a.length, bestEnd = 0;
        long[] dp = new long[n];
        int[] parent = new int[n];
        Arrays.fill(parent, -1);
        for (int i = 0; i < n; i++) {
            dp[i] = a[i];                                         // a[i] alone
            for (int j = 0; j < i; j++)
                if (a[j] < a[i] && dp[j] + a[i] > dp[i]) {
                    dp[i] = dp[j] + a[i];
                    parent[i] = j;
                }
            if (dp[i] > dp[bestEnd]) bestEnd = i;
        }
        for (int i = bestEnd; i != -1; i = parent[i]) seq.add(a[i]);
        Collections.reverse(seq);
        return dp[bestEnd];
    }

    record T(int[] a, long expected) {}

    public static void main(String[] args) {
        T[] tests = {
            new T(new int[]{1, 101, 2, 3, 100, 4, 5}, 106), new T(new int[]{10, 5, 4, 3}, 10),
            new T(new int[]{3, 4, 5, 10}, 22), new T(new int[]{7}, 7),
        };
        for (T t : tests) {
            long[][] memo = new long[t.a().length][t.a().length + 1];
            for (long[] row : memo) Arrays.fill(row, -1);
            List<Integer> seq = new ArrayList<>();
            long tab = msisTab(t.a(), seq);
            StringBuilder sb = new StringBuilder();
            sb.append("expected ").append(t.expected()).append(" vs got memo=")
              .append(msisMemo(0, -1, t.a(), memo)).append(" tab=").append(tab).append("  seq:");
            for (int x : seq) sb.append(" ").append(x);
            System.out.println(sb);
        }
    }
}
