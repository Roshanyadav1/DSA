// #99 Evaluate postfix expression
// Approach: scan tokens left to right. Operand -> push. Operator -> pop b (right), pop a (left),
//           push a op b. The single value left on the stack is the answer.
// Time    : O(n) over the tokens
// Space   : O(n) for the stack
import java.util.ArrayDeque;
import java.util.Deque;

public class Solution {
    static long evalPostfix(String[] tokens) {
        Deque<Long> st = new ArrayDeque<>();
        for (String t : tokens) {
            // a token is an operator only if it is a single + - * / character ("-3" is a number)
            if (t.length() == 1 && "+-*/".indexOf(t.charAt(0)) >= 0) {
                long b = st.pop();   // right operand is popped FIRST
                long a = st.pop();
                switch (t) {
                    case "+" -> st.push(a + b);
                    case "-" -> st.push(a - b);
                    case "*" -> st.push(a * b);
                    default -> st.push(a / b);   // Java, like C++, truncates toward zero
                }
            } else {
                st.push(Long.parseLong(t));
            }
        }
        return st.peek();
    }

    public static void main(String[] args) {
        System.out.println("2 3 1 * + 9 -  : expected -4 vs got "
                + evalPostfix(new String[]{"2", "3", "1", "*", "+", "9", "-"}));
        System.out.println("4 13 5 / +     : expected 6 vs got "
                + evalPostfix(new String[]{"4", "13", "5", "/", "+"}));
        System.out.println("-6 2 /         : expected -3 vs got " + evalPostfix(new String[]{"-6", "2", "/"}));
    }
}
