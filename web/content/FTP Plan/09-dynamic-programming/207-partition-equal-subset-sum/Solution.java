// #207 Partition Equal Subset Sum
// Approach: equal halves <=> a subset sums to total/2 (subset-sum DP).
//   dp[s] |= dp[s - x], dp[0] = true, s loop descending. Memo version included.
// Time: O(n * total/2)   Space: O(total/2) tabulation, O(n * total/2) memo
import java.util.Arrays;

public class Solution {
    // memo values: -1 unknown, 0 false, 1 true
    static boolean reachMemo(int i, int s, int[] a, int[][] memo) {
        if (s == 0) return true;
        if (i == a.length || s < 0) return false;
        if (memo[i][s] != -1) return memo[i][s] == 1;
        boolean res = reachMemo(i + 1, s, a, memo)                // put a[i] in the other half
                || (a[i] <= s && reachMemo(i + 1, s - a[i], a, memo)); // put a[i] in this half
        memo[i][s] = res ? 1 : 0;
        return res;
    }

    static boolean canPartitionMemo(int[] a) {
        int total = Arrays.stream(a).sum();
        if (total % 2 != 0) return false;                         // odd total can't split evenly
        int[][] memo = new int[a.length][total / 2 + 1];
        for (int[] row : memo) Arrays.fill(row, -1);
        return reachMemo(0, total / 2, a, memo);
    }

    static boolean canPartitionTab(int[] a) {
        int total = Arrays.stream(a).sum();
        if (total % 2 != 0) return false;
        int target = total / 2;
        boolean[] dp = new boolean[target + 1];
        dp[0] = true;                                             // empty subset
        for (int x : a) {
            for (int s = target; s >= x; s--)                     // descending: use x at most once
                if (dp[s - x]) dp[s] = true;
            if (dp[target]) return true;                          // early exit
        }
        return dp[target];
    }

    record T(int[] a, boolean expected) {}

    public static void main(String[] args) {
        T[] tests = {
            new T(new int[]{1, 5, 11, 5}, true), new T(new int[]{1, 2, 3, 5}, false),
            new T(new int[]{2}, false), new T(new int[]{2, 2}, true), new T(new int[]{1, 2, 5}, false),
        };
        for (T t : tests)
            System.out.println("expected " + t.expected() + " vs got memo=" + canPartitionMemo(t.a())
                    + " tab=" + canPartitionTab(t.a()));
    }
}
