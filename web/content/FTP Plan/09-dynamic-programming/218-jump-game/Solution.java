// #218 Jump Game
// Approach: good[i] = OR good[j] for j in (i, i + nums[i]], good[n-1] = true, fill right to left.
//   Memoization + tabulation, then the O(n) greedy "farthest reach" for comparison.
// Time: O(n^2) DP, O(n) greedy   Space: O(n) DP, O(1) greedy
import java.util.Arrays;

public class Solution {
    // memo: -1 unknown, 0 bad, 1 good
    static boolean canMemo(int i, int[] a, int[] memo) {
        int n = a.length;
        if (i == n - 1) return true;
        if (memo[i] != -1) return memo[i] == 1;
        for (int j = i + 1; j <= Math.min(n - 1, i + a[i]); j++)
            if (canMemo(j, a, memo)) { memo[i] = 1; return true; }
        memo[i] = 0;
        return false;
    }

    static boolean canTab(int[] a) {
        int n = a.length;
        boolean[] good = new boolean[n];
        good[n - 1] = true;
        for (int i = n - 2; i >= 0; i--)                          // targets to the right are ready
            for (int j = i + 1; j <= Math.min(n - 1, i + a[i]) && !good[i]; j++)
                if (good[j]) good[i] = true;
        return good[0];
    }

    static boolean canGreedy(int[] a) {
        int far = 0;                                              // farthest reachable index
        for (int i = 0; i < a.length; i++) {
            if (i > far) return false;                            // i is unreachable
            far = Math.max(far, i + a[i]);
        }
        return true;
    }

    record T(int[] a, boolean expected) {}

    public static void main(String[] args) {
        T[] tests = {
            new T(new int[]{2, 3, 1, 1, 4}, true), new T(new int[]{3, 2, 1, 0, 4}, false),
            new T(new int[]{0}, true), new T(new int[]{0, 1}, false), new T(new int[]{2, 0, 0}, true),
        };
        for (T t : tests) {
            int[] memo = new int[t.a().length];
            Arrays.fill(memo, -1);
            System.out.println("expected " + t.expected() + " vs got memo=" + canMemo(0, t.a(), memo)
                    + " tab=" + canTab(t.a()) + " greedy=" + canGreedy(t.a()));
        }
    }
}
