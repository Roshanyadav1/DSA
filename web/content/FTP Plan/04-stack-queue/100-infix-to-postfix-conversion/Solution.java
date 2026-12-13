// #100 Infix to postfix conversion (Shunting-yard)
// Approach: operands go straight to the output. Operators wait on a stack: before pushing op,
//           pop every operator with higher precedence (or equal precedence if op is
//           left-associative). '(' is pushed; ')' pops until the matching '('.
// Time    : O(n)
// Space   : O(n) for the operator stack and output
import java.util.ArrayDeque;
import java.util.Deque;

public class Solution {
    static int prec(char c) {
        if (c == '^') return 3;
        if (c == '*' || c == '/') return 2;
        if (c == '+' || c == '-') return 1;
        return 0;   // '(' has the lowest priority so it is never popped by an operator
    }

    static String infixToPostfix(String s) {
        StringBuilder out = new StringBuilder();
        Deque<Character> ops = new ArrayDeque<>();
        for (char c : s.toCharArray()) {
            if (Character.isLetterOrDigit(c)) {
                out.append(c);                                   // operand
            } else if (c == '(') {
                ops.push(c);
            } else if (c == ')') {
                while (ops.peek() != '(') out.append(ops.pop());
                ops.pop();                                       // discard '('
            } else {
                // '^' is right-associative: a^b^c = a^(b^c), so do NOT pop an equal '^'
                while (!ops.isEmpty() && (prec(ops.peek()) > prec(c)
                        || (prec(ops.peek()) == prec(c) && c != '^'))) {
                    out.append(ops.pop());
                }
                ops.push(c);
            }
        }
        while (!ops.isEmpty()) out.append(ops.pop());
        return out.toString();
    }

    public static void main(String[] args) {
        System.out.println("a*(b+c)-d : expected abc+*d- vs got " + infixToPostfix("a*(b+c)-d"));
        System.out.println("a+b*(c^d-e)^(f+g*h)-i : expected abcd^e-fgh*+^*+i- vs got "
                + infixToPostfix("a+b*(c^d-e)^(f+g*h)-i"));
        System.out.println("a^b^c : expected abc^^ vs got " + infixToPostfix("a^b^c"));
    }
}
