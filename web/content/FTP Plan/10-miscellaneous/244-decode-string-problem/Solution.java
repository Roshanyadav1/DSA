// #244 Decode String Problem
// Approach: Stack of saved contexts. On '[' push (string built so far, repeat count) and start
//           fresh; on ']' pop and set cur = prev + cur repeated k times. Digits accumulate.
// Time    : O(output length)
// Space   : O(output length)
import java.util.ArrayDeque;
import java.util.Deque;

public class Solution {
    // saved outer context: the string built so far and the repeat count of the inner part
    record Frame(StringBuilder prev, int times) {}

    static String decodeString(String s) {
        Deque<Frame> st = new ArrayDeque<>();
        StringBuilder cur = new StringBuilder();
        int k = 0;
        for (int i = 0; i < s.length(); i++) {
            char ch = s.charAt(i);
            if (Character.isDigit(ch)) {
                k = k * 10 + (ch - '0');        // multi-digit counts like 12[a]
            } else if (ch == '[') {
                st.push(new Frame(cur, k));     // pause the outer level
                cur = new StringBuilder();
                k = 0;
            } else if (ch == ']') {
                Frame f = st.pop();
                StringBuilder rep = f.prev();
                for (int t = 0; t < f.times(); t++) rep.append(cur);   // repeat inner part
                cur = rep;
            } else {
                cur.append(ch);
            }
        }
        return cur.toString();
    }

    public static void main(String[] args) {
        String[][] tests = {
            {"3[a]2[bc]", "aaabcbc"},
            {"3[a2[c]]", "accaccacc"},
            {"2[abc]3[cd]ef", "abcabccdcdcdef"},
            {"10[x]", "xxxxxxxxxx"},
        };
        for (String[] t : tests)
            System.out.println(t[0] + ": expected " + t[1] + " vs got " + decodeString(t[0]));
    }
}
