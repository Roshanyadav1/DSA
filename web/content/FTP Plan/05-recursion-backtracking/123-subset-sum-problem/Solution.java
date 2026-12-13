// #123 Subset sum problem
// Approach: take/skip recursion on (index, remaining sum) with memoization; then rebuild one subset.
// Time: O(n * sum)   Space: O(n * sum) memo + O(n) recursion
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

public class Solution {
    static class SubsetSum {
        int[] a;
        int[][] memo;   // -1 unknown, 0 false, 1 true

        boolean can(int i, int rem) {
            if (rem == 0) return true;                  // empty remainder: done
            if (i == a.length) return false;            // no elements left
            if (memo[i][rem] != -1) return memo[i][rem] == 1;
            boolean take = a[i] <= rem && can(i + 1, rem - a[i]);
            boolean skip = can(i + 1, rem);
            boolean r = take || skip;
            memo[i][rem] = r ? 1 : 0;
            return r;
        }

        // returns whether sum is reachable; fills `picked` with one valid subset
        boolean solve(int[] arr, int sum, List<Integer> picked) {
            a = arr;
            memo = new int[a.length + 1][sum + 1];
            for (int[] row : memo) Arrays.fill(row, -1);
            picked.clear();
            if (!can(0, sum)) return false;
            int rem = sum;
            for (int i = 0; i < a.length && rem > 0; i++) {
                if (a[i] <= rem && can(i + 1, rem - a[i])) {   // taking a[i] still leads to a solution
                    picked.add(a[i]);
                    rem -= a[i];
                }
            }
            return true;
        }
    }

    public static void main(String[] args) {
        int[] arr = {3, 34, 4, 12, 5, 2};
        SubsetSum s = new SubsetSum();
        int[] sums = {9, 30, 0, 60};
        boolean[] expected = {true, false, true, true};
        for (int t = 0; t < sums.length; t++) {
            List<Integer> picked = new ArrayList<>();
            boolean got = s.solve(arr, sums[t], picked);
            StringBuilder sb = new StringBuilder("sum = " + sums[t] + ": expected " + expected[t] + " vs got " + got);
            if (got) {
                sb.append("  subset {");
                for (int i = 0; i < picked.size(); i++) sb.append(i > 0 ? ", " : "").append(picked.get(i));
                sb.append("}");
            }
            System.out.println(sb);
        }
    }
}
