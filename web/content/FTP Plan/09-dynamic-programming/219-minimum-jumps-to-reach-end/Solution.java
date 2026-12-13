// #219 Minimum Jumps to Reach End
// Approach: dp[i] = 1 + min dp[j] for j in (i, i + nums[i]], dp[n-1] = 0, fill right to left.
//   Memoization + tabulation, then the O(n) greedy BFS-by-levels. -1 if unreachable.
// Time: O(n^2) DP, O(n) greedy   Space: O(n) DP, O(1) greedy
import java.util.Arrays;

public class Solution {
    static final int INF = 1_000_000_000;

    static int jumpsMemo(int i, int[] a, int[] memo) {
        int n = a.length;
        if (i == n - 1) return 0;
        if (memo[i] != -1) return memo[i];
        int best = INF;
        for (int j = i + 1; j <= Math.min(n - 1, i + a[i]); j++)
            best = Math.min(best, 1 + jumpsMemo(j, a, memo));     // jump i -> j, then best from j
        return memo[i] = Math.min(best, INF);                     // clamp INF + 1 back to INF
    }

    static int jumpsTab(int[] a) {
        int n = a.length;
        int[] dp = new int[n];
        Arrays.fill(dp, INF);
        dp[n - 1] = 0;
        for (int i = n - 2; i >= 0; i--)
            for (int j = i + 1; j <= Math.min(n - 1, i + a[i]); j++)
                if (dp[j] != INF) dp[i] = Math.min(dp[i], dp[j] + 1);
        return dp[0] == INF ? -1 : dp[0];
    }

    static int jumpsGreedy(int[] a) {
        int n = a.length, jumps = 0, curEnd = 0, far = 0;
        for (int i = 0; i < n - 1; i++) {                         // stop before the last index
            far = Math.max(far, i + a[i]);                        // best reach from this level
            if (i == curEnd) {                                    // level finished: take a jump
                if (far <= i) return -1;                          // cannot move past i
                jumps++;
                curEnd = far;
            }
        }
        return jumps;
    }

    record T(int[] a, int expected) {}

    public static void main(String[] args) {
        T[] tests = {
            new T(new int[]{2, 3, 1, 1, 4}, 2), new T(new int[]{1, 0, 3}, -1), new T(new int[]{0}, 0),
            new T(new int[]{2, 3, 0, 1, 4}, 2), new T(new int[]{1, 3, 5, 8, 9, 2, 6, 7, 6, 8, 9}, 3),
        };
        for (T t : tests) {
            int[] memo = new int[t.a().length];
            Arrays.fill(memo, -1);
            int m = jumpsMemo(0, t.a(), memo);
            System.out.println("expected " + t.expected() + " vs got memo=" + (m >= INF ? -1 : m)
                    + " tab=" + jumpsTab(t.a()) + " greedy=" + jumpsGreedy(t.a()));
        }
    }
}
