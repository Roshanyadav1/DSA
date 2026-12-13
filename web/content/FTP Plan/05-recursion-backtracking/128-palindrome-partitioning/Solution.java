// #128 Palindrome partitioning (backtracking)
// Approach: precompute isPal[i][j] with DP, then backtrack: choose a palindromic prefix, recurse on the rest.
// Time: O(n * 2^n)   Space: O(n^2) table + O(n) recursion (excluding output)
import java.util.ArrayList;
import java.util.List;

public class Solution {
    static class PalPartition {
        String s;
        boolean[][] isPal;
        List<String> path;
        List<List<String>> res;

        void dfs(int start) {
            int n = s.length();
            if (start == n) {                       // whole string consumed
                res.add(new ArrayList<>(path));
                return;
            }
            for (int end = start; end < n; end++) {
                if (!isPal[start][end]) continue;   // prune non-palindromic pieces
                path.add(s.substring(start, end + 1));
                dfs(end + 1);
                path.remove(path.size() - 1);
            }
        }

        List<List<String>> partition(String str) {
            s = str;
            int n = s.length();
            isPal = new boolean[n][n];
            for (int i = n - 1; i >= 0; i--)        // i downward so isPal[i+1][j-1] is ready
                for (int j = i; j < n; j++)
                    isPal[i][j] = s.charAt(i) == s.charAt(j) && (j - i < 2 || isPal[i + 1][j - 1]);
            res = new ArrayList<>();
            path = new ArrayList<>();
            dfs(0);
            return res;
        }
    }

    static String show(List<List<String>> v) {
        StringBuilder r = new StringBuilder("[");
        for (int i = 0; i < v.size(); i++) {
            r.append(i > 0 ? ", [" : "[");
            for (int j = 0; j < v.get(i).size(); j++) r.append(j > 0 ? ",\"" : "\"").append(v.get(i).get(j)).append('"');
            r.append(']');
        }
        return r.append(']').toString();
    }

    public static void main(String[] args) {
        PalPartition p = new PalPartition();
        System.out.println("s = aab: expected [[\"a\",\"a\",\"b\"], [\"aa\",\"b\"]]\n         got      " + show(p.partition("aab")));
        System.out.println("s = a:   expected [[\"a\"]]\n         got      " + show(p.partition("a")));
        System.out.println("s = aaaa count: expected 8 vs got " + p.partition("aaaa").size());
    }
}
