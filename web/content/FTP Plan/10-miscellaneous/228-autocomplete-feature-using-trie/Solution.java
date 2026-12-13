// #228 Autocomplete Feature using Trie
// Approach: Build a trie of all products. Walk it along the typed word; for every prefix node,
//           DFS its subtree in a->z order and collect the first 3 complete words (they are the
//           lexicographically smallest).
// Time    : O(total chars) build + O(L + DFS until 3 words) per prefix
// Space   : O(total chars * 26)
import java.util.ArrayList;
import java.util.List;

public class Solution {
    static class Autocomplete {
        private static final class Node {
            final Node[] child = new Node[26];
            boolean isEnd = false;
        }

        private final Node root = new Node();

        // DFS in alphabetical order; stop as soon as k words are collected
        private void collect(Node n, StringBuilder path, List<String> out, int k) {
            if (out.size() == k) return;
            if (n.isEnd) out.add(path.toString());
            for (int c = 0; c < 26 && out.size() < k; c++) {
                if (n.child[c] == null) continue;
                path.append((char) ('a' + c));
                collect(n.child[c], path, out, k);
                path.setLength(path.length() - 1);   // backtrack
            }
        }

        public void insert(String w) {
            Node cur = root;
            for (int i = 0; i < w.length(); i++) {
                int c = w.charAt(i) - 'a';
                if (cur.child[c] == null) cur.child[c] = new Node();
                cur = cur.child[c];
            }
            cur.isEnd = true;
        }

        public List<List<String>> suggest(String typed) { return suggest(typed, 3); }

        public List<List<String>> suggest(String typed, int k) {
            List<List<String>> res = new ArrayList<>();
            Node cur = root;
            StringBuilder prefix = new StringBuilder();
            for (int i = 0; i < typed.length(); i++) {
                char ch = typed.charAt(i);
                prefix.append(ch);
                if (cur != null) cur = cur.child[ch - 'a'];   // once null, stays null
                List<String> out = new ArrayList<>();
                if (cur != null) collect(cur, new StringBuilder(prefix), out, k);
                res.add(out);
            }
            return res;
        }
    }

    static String show(List<String> v) {
        return "[" + String.join(",", v) + "]";
    }

    public static void main(String[] args) {
        Autocomplete ac = new Autocomplete();
        for (String w : new String[]{"mobile", "mouse", "moneypot", "monitor", "mousepad"}) ac.insert(w);
        String[] expected = {"[mobile,moneypot,monitor]", "[mobile,moneypot,monitor]",
                             "[mouse,mousepad]", "[mouse,mousepad]", "[mouse,mousepad]"};
        List<List<String>> got = ac.suggest("mouse");
        for (int i = 0; i < got.size(); i++)
            System.out.println("prefix " + "mouse".substring(0, i + 1) + ": expected " + expected[i]
                    + " vs got " + show(got.get(i)));

        Autocomplete ac2 = new Autocomplete();
        ac2.insert("havana");
        List<List<String>> g2 = ac2.suggest("tat");
        System.out.println("prefix t (no match): expected [] vs got " + show(g2.get(0)));
    }
}
