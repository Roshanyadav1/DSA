// #115 Print all permutations of a string
// Approach: sort, then backtrack with used[]; skip a duplicate char unless its equal left twin is used.
// Time: O(n * n!)   Space: O(n) recursion (excluding output)
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

public class Solution {
    static void dfs(char[] s, boolean[] used, StringBuilder path, List<String> out) {
        if (path.length() == s.length) {
            out.add(path.toString());
            return;
        }
        for (int i = 0; i < s.length; i++) {
            if (used[i]) continue;
            // equal chars must be taken left-to-right, otherwise we'd produce duplicates
            if (i > 0 && s[i] == s[i - 1] && !used[i - 1]) continue;
            used[i] = true;
            path.append(s[i]);
            dfs(s, used, path, out);
            path.deleteCharAt(path.length() - 1);   // un-choose
            used[i] = false;
        }
    }

    static List<String> permutations(String str) {
        char[] s = str.toCharArray();
        Arrays.sort(s);                             // lexicographic order + groups duplicates
        List<String> out = new ArrayList<>();
        dfs(s, new boolean[s.length], new StringBuilder(), out);
        return out;
    }

    public static void main(String[] args) {
        String[][] tests = {
            {"ABC", "ABC ACB BAC BCA CAB CBA"},
            {"AAB", "AAB ABA BAA"},
            {"Z", "Z"},
        };
        for (String[] t : tests) {
            System.out.println("s = " + t[0] + "\n  expected: " + t[1]
                    + "\n  got:      " + String.join(" ", permutations(t[0])));
        }
    }
}
