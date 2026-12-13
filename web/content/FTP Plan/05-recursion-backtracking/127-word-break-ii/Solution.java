// #127 Word Break II (backtracking)
// Approach: choose a dictionary word that is a prefix of s[i..], recurse on the rest,
//           memoize suffix start -> list of sentences.
// Time: O(2^n * n) worst case (output can be exponential)   Space: O(2^n * n) memo, O(n) recursion
import java.util.ArrayList;
import java.util.HashMap;
import java.util.HashSet;
import java.util.List;
import java.util.Map;
import java.util.Set;

public class Solution {
    static class WordBreak {
        String s;
        Set<String> dict;
        int maxLen;
        Map<Integer, List<String>> memo;

        List<String> solve(int i) {
            List<String> cached = memo.get(i);
            if (cached != null) return cached;
            List<String> res = new ArrayList<>();
            if (i == s.length()) {
                res.add("");                            // one empty sentence: end of string
            } else {
                for (int j = i + 1; j <= s.length() && j - i <= maxLen; j++) {
                    String word = s.substring(i, j);
                    if (!dict.contains(word)) continue; // prefix must be a dictionary word
                    for (String rest : solve(j))
                        res.add(rest.isEmpty() ? word : word + " " + rest);
                }
            }
            memo.put(i, res);
            return res;
        }

        List<String> wordBreak(String str, String[] words) {
            s = str;
            dict = new HashSet<>(List.of(words));
            maxLen = 0;
            for (String w : words) maxLen = Math.max(maxLen, w.length());
            memo = new HashMap<>();
            return solve(0);
        }
    }

    static String show(List<String> v) {
        StringBuilder r = new StringBuilder("[");
        for (int i = 0; i < v.size(); i++) r.append(i > 0 ? ", \"" : "\"").append(v.get(i)).append('"');
        return r.append(']').toString();
    }

    public static void main(String[] args) {
        WordBreak wb = new WordBreak();
        String[] d1 = {"cat", "cats", "and", "sand", "dog"};
        String[] d2 = {"apple", "pen", "applepen", "pine", "pineapple"};
        System.out.println("expected [\"cat sand dog\", \"cats and dog\"]\ngot      " + show(wb.wordBreak("catsanddog", d1)));
        System.out.println("expected [\"pine apple pen apple\", \"pine applepen apple\", \"pineapple pen apple\"]\ngot      "
                + show(wb.wordBreak("pineapplepenapple", d2)));
        System.out.println("expected []\ngot      " + show(wb.wordBreak("catsandog", d1)));
    }
}
