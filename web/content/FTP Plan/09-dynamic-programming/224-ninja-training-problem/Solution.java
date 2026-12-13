// #224 Ninja Training Problem
// Approach: state = (day, activity done that day).
//   dp[i][a] = points[i][a] + max over b != a of dp[i-1][b], dp[0][a] = points[0][a].
//   Memoization f(day, last banned) + tabulation + O(1)-space rolling version.
// Time: O(n * 9)   Space: O(n * 3) table, O(1) rolling
import java.util.Arrays;

public class Solution {
    // f(day, last): best for days 0..day when activity `last` can't be used on `day` (3 = none banned)
    static int ninjaMemo(int day, int last, int[][] p, int[][] memo) {
        if (day < 0) return 0;
        if (memo[day][last] != -1) return memo[day][last];
        int res = 0;
        for (int a = 0; a < 3; a++)
            if (a != last) res = Math.max(res, p[day][a] + ninjaMemo(day - 1, a, p, memo)); // a bans day-1's a
        return memo[day][last] = res;
    }

    static int max3(int[] r) {
        return Math.max(r[0], Math.max(r[1], r[2]));
    }

    static int ninjaTab(int[][] p) {
        int n = p.length;
        int[][] dp = new int[n][3];
        dp[0] = p[0].clone();
        for (int i = 1; i < n; i++)
            for (int a = 0; a < 3; a++) {
                int bestPrev = 0;
                for (int b = 0; b < 3; b++)
                    if (b != a) bestPrev = Math.max(bestPrev, dp[i - 1][b]); // yesterday must differ
                dp[i][a] = p[i][a] + bestPrev;
            }
        return max3(dp[n - 1]);
    }

    static int ninjaRolling(int[][] p) {
        int[] prev = p[0].clone();
        for (int i = 1; i < p.length; i++) {
            int[] cur = new int[3];
            for (int a = 0; a < 3; a++)
                cur[a] = p[i][a] + Math.max(prev[(a + 1) % 3], prev[(a + 2) % 3]); // the two other activities
            prev = cur;
        }
        return max3(prev);
    }

    record T(int[][] p, int expected) {}

    public static void main(String[] args) {
        T[] tests = {
            new T(new int[][]{{10, 40, 70}, {20, 50, 80}, {30, 60, 90}}, 210),
            new T(new int[][]{{1, 2, 5}, {3, 1, 1}, {3, 3, 3}}, 11),
            new T(new int[][]{{10, 50, 1}, {5, 100, 11}}, 110),
            new T(new int[][]{{7, 3, 9}}, 9),
        };
        for (T t : tests) {
            int[][] memo = new int[t.p().length][4];
            for (int[] row : memo) Arrays.fill(row, -1);
            System.out.println("expected " + t.expected() + " vs got memo="
                    + ninjaMemo(t.p().length - 1, 3, t.p(), memo)
                    + " tab=" + ninjaTab(t.p()) + " rolling=" + ninjaRolling(t.p()));
        }
    }
}
