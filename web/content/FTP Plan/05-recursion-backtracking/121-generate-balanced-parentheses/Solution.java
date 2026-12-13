// #121 Generate balanced parentheses
// Approach: backtracking that only builds valid prefixes: add '(' while open < n, ')' while close < open.
// Time: O(4^n / sqrt(n)) (Catalan many results x O(n))   Space: O(n) recursion
import java.util.ArrayList;
import java.util.List;

public class Solution {
    static void dfs(int n, int open, int close, StringBuilder cur, List<String> out) {
        if (cur.length() == 2 * n) {
            out.add(cur.toString());
            return;
        }
        if (open < n) {                         // still have '(' left to use
            cur.append('(');
            dfs(n, open + 1, close, cur, out);
            cur.deleteCharAt(cur.length() - 1);
        }
        if (close < open) {                     // only close what has been opened
            cur.append(')');
            dfs(n, open, close + 1, cur, out);
            cur.deleteCharAt(cur.length() - 1);
        }
    }

    static List<String> generateParenthesis(int n) {
        List<String> out = new ArrayList<>();
        dfs(n, 0, 0, new StringBuilder(), out);
        return out;
    }

    public static void main(String[] args) {
        System.out.println("n = 3:\n  expected ((())) (()()) (())() ()(()) ()()()\n  got      "
                + String.join(" ", generateParenthesis(3)));
        System.out.println("n = 1: expected () vs got " + String.join(" ", generateParenthesis(1)));
        System.out.println("n = 8 count: expected 1430 vs got " + generateParenthesis(8).size());
    }
}
