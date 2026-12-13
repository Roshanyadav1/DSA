// #59 Rabin-Karp string matching
// Approach: polynomial rolling hash of each m-length window; on hash match verify directly.
// Time: O(n + m) expected (O(n*m) worst case with collisions)   Space: O(1) extra
import java.util.ArrayList;
import java.util.List;

public class Solution {
    static List<Integer> rabinKarp(String txt, String pat) {
        List<Integer> res = new ArrayList<>();
        int n = txt.length(), m = pat.length();
        if (m == 0 || m > n) return res;
        final long B = 256, M = 1_000_000_007L;
        long power = 1;                               // B^(m-1) mod M: weight of the leading char
        for (int i = 0; i < m - 1; i++) power = power * B % M;

        long hp = 0, ht = 0;
        for (int i = 0; i < m; i++) {
            hp = (hp * B + pat.charAt(i)) % M;
            ht = (ht * B + txt.charAt(i)) % M;
        }
        for (int i = 0; i + m <= n; i++) {
            if (hp == ht && txt.startsWith(pat, i))   // verify to rule out collisions
                res.add(i);
            if (i + m < n) {
                // remove txt[i], shift left by one "digit", add txt[i+m]
                ht = (ht - txt.charAt(i) * power % M + M) % M;   // +M keeps it non-negative
                ht = (ht * B + txt.charAt(i + m)) % M;
            }
        }
        return res;
    }

    public static void main(String[] args) {
        String[][] tests = {
            {"GEEKSFORGEEKS", "GEEK"}, {"AABAACAADAABAABA", "AABA"}, {"AAAA", "AA"}, {"ABC", "ABCD"}};
        List<List<Integer>> expected = List.of(List.of(0, 8), List.of(0, 9, 12), List.of(0, 1, 2), List.of());
        for (int i = 0; i < tests.length; i++)
            System.out.println(tests[i][0] + " / " + tests[i][1] + ": expected " + expected.get(i)
                + " vs got " + rabinKarp(tests[i][0], tests[i][1]));
    }
}
