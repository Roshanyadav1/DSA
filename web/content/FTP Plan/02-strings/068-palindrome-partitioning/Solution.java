// #68 Palindrome Partitioning
// Approach: precompute isPal[i][j] with DP, then backtrack over the end of the next piece.
// Time: O(n * 2^n)   Space: O(n^2) + O(n) recursion
import java.util.ArrayList;
import java.util.List;

public class Solution {
    // Holds the DP table and backtracking state (the C++ class Solution).
    static class Partitioner {
        private boolean[][] isPal;
        private final List<List<String>> res = new ArrayList<>();
        private final List<String> path = new ArrayList<>();

        private void backtrack(String s, int start) {
            if (start == s.length()) { res.add(new ArrayList<>(path)); return; }   // used every char: save a copy
            for (int e = start; e < s.length(); e++) {
                if (!isPal[start][e]) continue;
                path.add(s.substring(start, e + 1));        // choose
                backtrack(s, e + 1);                        // explore the rest
                path.remove(path.size() - 1);               // un-choose
            }
        }

        List<List<String>> partition(String s) {
            int n = s.length();
            isPal = new boolean[n][n];
            for (int i = n - 1; i >= 0; i--)                // bottom-up so isPal[i+1][j-1] is ready
                for (int j = i; j < n; j++)
                    isPal[i][j] = s.charAt(i) == s.charAt(j) && (j - i < 2 || isPal[i + 1][j - 1]);
            res.clear();
            path.clear();
            backtrack(s, 0);
            return res;
        }
    }

    static String show(List<List<String>> v) {
        StringBuilder out = new StringBuilder("[");
        for (int i = 0; i < v.size(); i++) {
            out.append(i > 0 ? ", [" : "[").append(String.join(",", v.get(i))).append("]");
        }
        return out.append("]").toString();
    }

    public static void main(String[] args) {
        Partitioner sol = new Partitioner();
        String[] ss = {"aab", "a", "aba"};
        List<List<List<String>>> expected = List.of(
            List.of(List.of("a", "a", "b"), List.of("aa", "b")),
            List.of(List.of("a")),
            List.of(List.of("a", "b", "a"), List.of("aba")));
        for (int i = 0; i < ss.length; i++)
            System.out.println("\"" + ss[i] + "\": expected " + show(expected.get(i)) + " vs got " + show(sol.partition(ss[i])));
    }
}
