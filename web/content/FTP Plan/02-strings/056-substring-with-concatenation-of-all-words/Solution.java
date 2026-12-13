// #56 Substring with concatenation of all words
// Approach: w sliding windows (one per offset 0..w-1) that move in word-sized chunks, matching counts.
// Time: O(n * w)   Space: O(m * w)
import java.util.ArrayList;
import java.util.Collections;
import java.util.HashMap;
import java.util.List;
import java.util.Map;

public class Solution {
    static List<Integer> findSubstring(String s, String[] words) {
        List<Integer> res = new ArrayList<>();
        int n = s.length(), m = words.length, w = words[0].length();
        if (n < m * w) return res;
        Map<String, Integer> target = new HashMap<>();
        for (String word : words) target.merge(word, 1, Integer::sum);

        for (int offset = 0; offset < w; offset++) {          // every possible chunk alignment
            Map<String, Integer> window = new HashMap<>();
            int l = offset, count = 0;
            for (int r = offset; r + w <= n; r += w) {
                String word = s.substring(r, r + w);
                if (!target.containsKey(word)) {               // not a word: restart after it
                    window.clear();
                    count = 0;
                    l = r + w;
                    continue;
                }
                window.merge(word, 1, Integer::sum);
                count++;
                while (window.get(word) > target.get(word)) {  // too many copies: drop from the left
                    window.merge(s.substring(l, l + w), -1, Integer::sum);
                    count--;
                    l += w;
                }
                if (count == m) {                              // window holds exactly all words
                    res.add(l);
                    window.merge(s.substring(l, l + w), -1, Integer::sum);  // slide one chunk
                    count--;
                    l += w;
                }
            }
        }
        Collections.sort(res);
        return res;
    }

    public static void main(String[] args) {
        String[] ss = {"barfoothefoobarman", "barfoofoobarthefoobarman", "wordgoodgoodgoodbestword"};
        String[][] words = {{"foo", "bar"}, {"bar", "foo", "the"}, {"word", "good", "best", "word"}};
        List<List<Integer>> expected = List.of(List.of(0, 9), List.of(6, 9, 12), List.of());
        for (int i = 0; i < ss.length; i++)
            System.out.println("\"" + ss[i] + "\": expected " + expected.get(i) + " vs got "
                + findSubstring(ss[i], words[i]));
    }
}
