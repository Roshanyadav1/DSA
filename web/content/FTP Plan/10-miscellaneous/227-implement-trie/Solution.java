// #227 Implement Trie (Prefix Tree)
// Approach: Each node holds 26 child references and an isEnd flag. insert creates missing nodes;
//           search and startsWith share a walk() helper (search also needs isEnd).
// Time    : O(L) per operation (L = word/prefix length)
// Space   : O(total inserted characters * 26)
public class Solution {
    static class Trie {
        private static final class Node {
            final Node[] child = new Node[26];   // null = no edge for that letter
            boolean isEnd = false;               // a word ends exactly here
        }

        private final Node root = new Node();

        private Node walk(String s) {
            Node cur = root;
            for (int i = 0; i < s.length(); i++) {
                cur = cur.child[s.charAt(i) - 'a'];
                if (cur == null) return null;    // path breaks -> no such prefix
            }
            return cur;
        }

        public void insert(String word) {
            Node cur = root;
            for (int k = 0; k < word.length(); k++) {
                int i = word.charAt(k) - 'a';
                if (cur.child[i] == null) cur.child[i] = new Node();   // create missing edge
                cur = cur.child[i];
            }
            cur.isEnd = true;
        }

        public boolean search(String word) {
            Node n = walk(word);
            return n != null && n.isEnd;         // path exists AND a word ends here
        }

        public boolean startsWith(String prefix) { return walk(prefix) != null; }
    }

    public static void main(String[] args) {
        Trie t = new Trie();
        t.insert("apple");
        System.out.println("search(apple):    expected true  vs got " + t.search("apple"));
        System.out.println("search(app):      expected false vs got " + t.search("app"));
        System.out.println("startsWith(app):  expected true  vs got " + t.startsWith("app"));
        t.insert("app");
        System.out.println("search(app):      expected true  vs got " + t.search("app"));
        System.out.println("startsWith(b):    expected false vs got " + t.startsWith("b"));
    }
}
