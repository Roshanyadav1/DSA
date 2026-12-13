// #69 Count distinct substrings
// Approach: insert every suffix into a Trie; each newly created node is one new distinct substring.
// Time: O(n^2)   Space: O(n^2) nodes worst case
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

public class Solution {
    static long countDistinctSubstrings(String s) {
        List<int[]> trie = new ArrayList<>();   // node pool; node 0 is the root, -1 = no child
        int[] root = new int[26];
        Arrays.fill(root, -1);
        trie.add(root);
        long count = 0;
        for (int i = 0; i < s.length(); i++) {            // insert suffix s[i..]
            int node = 0;
            for (int j = i; j < s.length(); j++) {
                int c = s.charAt(j) - 'a';
                if (trie.get(node)[c] == -1) {            // unseen prefix-of-suffix = new substring
                    trie.get(node)[c] = trie.size();
                    int[] fresh = new int[26];
                    Arrays.fill(fresh, -1);
                    trie.add(fresh);
                    count++;
                }
                node = trie.get(node)[c];
            }
        }
        return count;                                     // add 1 if the empty substring counts
    }

    public static void main(String[] args) {
        Object[][] tests = {{"ababa", 9L}, {"aaa", 3L}, {"aba", 5L}, {"abcd", 10L}};
        for (Object[] t : tests)
            System.out.println("\"" + t[0] + "\": expected " + t[1] + " vs got " + countDistinctSubstrings((String) t[0]));
    }
}
