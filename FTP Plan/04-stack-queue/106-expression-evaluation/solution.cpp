// #106 Expression evaluation (infix with precedence)
// Approach: two stacks (Dijkstra). `vals` holds numbers, `ops` holds operators and '('.
//           Before pushing an operator, apply every stacked operator with precedence >= its own
//           (left-associative). ')' applies operators back to '('. Unary minus is handled by
//           pushing a 0 first, turning "-x" into "0-x".
// Time    : O(n)
// Space   : O(n)
#include <bits/stdc++.h>
using namespace std;

int prec(char op) { return (op == '+' || op == '-') ? 1 : (op == '*' || op == '/') ? 2 : 0; }

void applyTop(stack<long long>& vals, stack<char>& ops) {
    long long b = vals.top(); vals.pop();   // right operand first
    long long a = vals.top(); vals.pop();
    char op = ops.top(); ops.pop();
    if (op == '+') vals.push(a + b);
    else if (op == '-') vals.push(a - b);
    else if (op == '*') vals.push(a * b);
    else vals.push(a / b);                  // truncates toward zero
}

long long evaluate(const string& s) {
    stack<long long> vals;
    stack<char> ops;
    bool expectOperand = true;              // true at start and after '(' or an operator
    for (size_t i = 0; i < s.size(); i++) {
        char c = s[i];
        if (c == ' ') continue;
        if (isdigit((unsigned char)c)) {
            long long num = 0;
            while (i < s.size() && isdigit((unsigned char)s[i])) num = num * 10 + (s[i++] - '0');
            i--;                            // the for-loop will advance again
            vals.push(num);
            expectOperand = false;
        } else if (c == '(') {
            ops.push(c);
            expectOperand = true;
        } else if (c == ')') {
            while (ops.top() != '(') applyTop(vals, ops);
            ops.pop();
            expectOperand = false;
        } else {
            if (expectOperand && c == '-') vals.push(0);   // unary minus: -x  ->  0 - x
            while (!ops.empty() && prec(ops.top()) >= prec(c)) applyTop(vals, ops);
            ops.push(c);
            expectOperand = true;
        }
    }
    while (!ops.empty()) applyTop(vals, ops);
    return vals.top();
}

int main() {
    cout << "2*(3+4)-10/2 : expected 9 vs got " << evaluate("2*(3+4)-10/2") << "\n";
    cout << " 3+5 / 2     : expected 5 vs got " << evaluate(" 3+5 / 2 ") << "\n";
    cout << "-(2+3)*4     : expected -20 vs got " << evaluate("-(2+3)*4") << "\n";
    cout << "10-2-3       : expected 5 vs got " << evaluate("10-2-3") << "\n";
    return 0;
}
