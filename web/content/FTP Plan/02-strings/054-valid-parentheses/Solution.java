// #54 Valid Parentheses
// Approach: stack of openers; every closer must match the most recent opener.
// Time: O(n)   Space: O(n)
import java.util.ArrayDeque;
import java.util.Deque;

public class Solution {
    static boolean isValid(String s) {
        if (s.length() % 2 == 1) return false;   // odd length can never be fully paired
        Deque<Character> st = new ArrayDeque<>();
        for (int i = 0; i < s.length(); i++) {
            char c = s.charAt(i);
            if (c == '(' || c == '[' || c == '{') {
                st.push(c);
            } else {
                if (st.isEmpty()) return false;  // closer with nothing to close
                char open = st.pop();
                if ((c == ')' && open != '(') || (c == ']' && open != '[') || (c == '}' && open != '{'))
                    return false;                // wrong type for the most recent opener
            }
        }
        return st.isEmpty();                     // leftover openers => invalid
    }

    public static void main(String[] args) {
        Object[][] tests = {
            {"()[]{}", true}, {"{[()]}", true}, {"([)]", false}, {"(((", false}, {")(", false}};
        for (Object[] t : tests)
            System.out.println("\"" + t[0] + "\": expected " + t[1] + " vs got " + isValid((String) t[0]));
    }
}
