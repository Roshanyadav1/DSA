// #95 Balanced parentheses
// Approach: push every opening bracket; on a closing bracket the stack top must be its matching
//           opener. At the end the stack must be empty.
// Time    : O(n)
// Space   : O(n) for the stack
import java.util.ArrayDeque;
import java.util.Deque;

public class Solution {
    static boolean isBalanced(String s) {
        Deque<Character> st = new ArrayDeque<>();
        for (char c : s.toCharArray()) {
            if (c == '(' || c == '[' || c == '{') {
                st.push(c);
            } else {
                char need = c == ')' ? '(' : c == ']' ? '[' : '{';
                if (st.isEmpty() || st.peek() != need) return false;   // closer with no / wrong opener
                st.pop();
            }
        }
        return st.isEmpty();   // leftover openers mean unbalanced
    }

    public static void main(String[] args) {
        String[] strs = {"{[()]}", "([)]", "((", "", ")("};
        boolean[] exp = {true, false, false, true, false};
        for (int i = 0; i < strs.length; i++)
            System.out.println("\"" + strs[i] + "\": expected " + exp[i] + " vs got " + isBalanced(strs[i]));
    }
}
