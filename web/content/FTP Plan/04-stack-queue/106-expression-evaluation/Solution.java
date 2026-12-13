// #106 Expression evaluation (infix with precedence)
// Approach: two stacks (Dijkstra). `vals` holds numbers, `ops` holds operators and '('.
//           Before pushing an operator, apply every stacked operator with precedence >= its own
//           (left-associative). ')' applies operators back to '('. Unary minus is handled by
//           pushing a 0 first, turning "-x" into "0-x".
// Time    : O(n)
// Space   : O(n)
import java.util.ArrayDeque;
import java.util.Deque;

public class Solution {
    static int prec(char op) {
        return (op == '+' || op == '-') ? 1 : (op == '*' || op == '/') ? 2 : 0;
    }

    static void applyTop(Deque<Long> vals, Deque<Character> ops) {
        long b = vals.pop();   // right operand first
        long a = vals.pop();
        char op = ops.pop();
        if (op == '+') vals.push(a + b);
        else if (op == '-') vals.push(a - b);
        else if (op == '*') vals.push(a * b);
        else vals.push(a / b);                  // truncates toward zero
    }

    static long evaluate(String s) {
        Deque<Long> vals = new ArrayDeque<>();
        Deque<Character> ops = new ArrayDeque<>();
        boolean expectOperand = true;           // true at start and after '(' or an operator
        for (int i = 0; i < s.length(); i++) {
            char c = s.charAt(i);
            if (c == ' ') continue;
            if (Character.isDigit(c)) {
                long num = 0;
                while (i < s.length() && Character.isDigit(s.charAt(i))) num = num * 10 + (s.charAt(i++) - '0');
                i--;                            // the for-loop will advance again
                vals.push(num);
                expectOperand = false;
            } else if (c == '(') {
                ops.push(c);
                expectOperand = true;
            } else if (c == ')') {
                while (ops.peek() != '(') applyTop(vals, ops);
                ops.pop();
                expectOperand = false;
            } else {
                if (expectOperand && c == '-') vals.push(0L);   // unary minus: -x  ->  0 - x
                while (!ops.isEmpty() && prec(ops.peek()) >= prec(c)) applyTop(vals, ops);
                ops.push(c);
                expectOperand = true;
            }
        }
        while (!ops.isEmpty()) applyTop(vals, ops);
        return vals.peek();
    }

    public static void main(String[] args) {
        System.out.println("2*(3+4)-10/2 : expected 9 vs got " + evaluate("2*(3+4)-10/2"));
        System.out.println(" 3+5 / 2     : expected 5 vs got " + evaluate(" 3+5 / 2 "));
        System.out.println("-(2+3)*4     : expected -20 vs got " + evaluate("-(2+3)*4"));
        System.out.println("10-2-3       : expected 5 vs got " + evaluate("10-2-3"));
    }
}
