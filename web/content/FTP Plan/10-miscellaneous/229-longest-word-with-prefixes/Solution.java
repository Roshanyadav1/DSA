// #229 Longest Word with Prefixes
// Approach: Insert all words into a trie, then DFS from the root stepping only into children
//           that end a word (so every prefix exists). Children are visited a->z and best is
//           replaced only on a strictly longer path -> lexicographically smallest on ties.
// Time    : O(total characters)
// Space   : O(total characters * 26)
public class Solution {
    static final class Node {
        final Node[] child = new Node[26];
        boolean isEnd = false;
    }

    static void dfs(Node n, StringBuilder path, String[] best) {
        if (path.length() > best[0].length()) best[0] = path.toString();   // strictly longer only
        for (int c = 0; c < 26; c++) {
            Node nx = n.child[c];
            if (nx == null || !nx.isEnd) continue;   // prefix must itself be a word
            path.append((char) ('a' + c));
            dfs(nx, path, best);
            path.setLength(path.length() - 1);       // backtrack
        }
    }

    static String longestWord(String[] words) {
        Node root = new Node();
        for (String w : words) {
            Node cur = root;
            for (int i = 0; i < w.length(); i++) {
                int c = w.charAt(i) - 'a';
                if (cur.child[c] == null) cur.child[c] = new Node();
                cur = cur.child[c];
            }
            cur.isEnd = true;
        }
        String[] best = {""};   // one-element array acts as a mutable out-parameter
        dfs(root, new StringBuilder(), best);
        return best[0];
    }

    public static void main(String[] args) {
        String[][] words = {
            {"a", "banana", "app", "appl", "ap", "apply", "apple"},
            {"w", "wo", "wor", "worl", "world"},
            {"abc", "bc"},
        };
        String[] exp = {"apple", "world", ""};
        for (int i = 0; i < words.length; i++)
            System.out.println("expected \"" + exp[i] + "\" vs got \"" + longestWord(words[i]) + "\"");
    }
}
