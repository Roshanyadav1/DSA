// #100 Infix to postfix conversion (Shunting-yard)
// Approach: operands go straight to the output. Operators wait on a stack: before pushing op,
//           pop every operator with higher precedence (or equal precedence if op is
//           left-associative). '(' is pushed; ')' pops until the matching '('.
// Time    : O(n)
// Space   : O(n) for the operator stack and output
#include <bits/stdc++.h>
using namespace std;

int prec(char c) {
    if (c == '^') return 3;
    if (c == '*' || c == '/') return 2;
    if (c == '+' || c == '-') return 1;
    return 0;   // '(' has the lowest priority so it is never popped by an operator
}

string infixToPostfix(const string& s) {
    string out;
    stack<char> ops;
    for (char c : s) {
        if (isalnum((unsigned char)c)) {
            out += c;                                   // operand
        } else if (c == '(') {
            ops.push(c);
        } else if (c == ')') {
            while (ops.top() != '(') { out += ops.top(); ops.pop(); }
            ops.pop();                                  // discard '('
        } else {
            // '^' is right-associative: a^b^c = a^(b^c), so do NOT pop an equal '^'
            while (!ops.empty() && (prec(ops.top()) > prec(c) ||
                                    (prec(ops.top()) == prec(c) && c != '^'))) {
                out += ops.top();
                ops.pop();
            }
            ops.push(c);
        }
    }
    while (!ops.empty()) { out += ops.top(); ops.pop(); }
    return out;
}

int main() {
    cout << "a*(b+c)-d : expected abc+*d- vs got " << infixToPostfix("a*(b+c)-d") << "\n";
    cout << "a+b*(c^d-e)^(f+g*h)-i : expected abcd^e-fgh*+^*+i- vs got "
         << infixToPostfix("a+b*(c^d-e)^(f+g*h)-i") << "\n";
    cout << "a^b^c : expected abc^^ vs got " << infixToPostfix("a^b^c") << "\n";
    return 0;
}
