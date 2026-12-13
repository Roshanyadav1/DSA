// #99 Evaluate postfix expression
// Approach: scan tokens left to right. Operand -> push. Operator -> pop b (right), pop a (left),
//           push a op b. The single value left on the stack is the answer.
// Time    : O(n) over the tokens
// Space   : O(n) for the stack
#include <bits/stdc++.h>
using namespace std;

long long evalPostfix(const vector<string>& tokens) {
    stack<long long> st;
    for (const string& t : tokens) {
        // a token is an operator only if it is a single + - * / character ("-3" is a number)
        if (t.size() == 1 && string("+-*/").find(t[0]) != string::npos) {
            long long b = st.top(); st.pop();   // right operand is popped FIRST
            long long a = st.top(); st.pop();
            if (t == "+") st.push(a + b);
            else if (t == "-") st.push(a - b);
            else if (t == "*") st.push(a * b);
            else st.push(a / b);                // C++ truncates toward zero
        } else {
            st.push(stoll(t));
        }
    }
    return st.top();
}

int main() {
    cout << "2 3 1 * + 9 -  : expected -4 vs got "
         << evalPostfix({"2", "3", "1", "*", "+", "9", "-"}) << "\n";
    cout << "4 13 5 / +     : expected 6 vs got "
         << evalPostfix({"4", "13", "5", "/", "+"}) << "\n";
    cout << "-6 2 /         : expected -3 vs got " << evalPostfix({"-6", "2", "/"}) << "\n";
    return 0;
}
