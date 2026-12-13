// #95 Balanced parentheses
// Approach: push every opening bracket; on a closing bracket the stack top must be its matching
//           opener. At the end the stack must be empty.
// Time    : O(n)
// Space   : O(n) for the stack
#include <bits/stdc++.h>
using namespace std;

bool isBalanced(const string& s) {
    stack<char> st;
    for (char c : s) {
        if (c == '(' || c == '[' || c == '{') {
            st.push(c);
        } else {
            char need = c == ')' ? '(' : c == ']' ? '[' : '{';
            if (st.empty() || st.top() != need) return false;   // closer with no / wrong opener
            st.pop();
        }
    }
    return st.empty();   // leftover openers mean unbalanced
}

int main() {
    vector<pair<string, bool>> tests = {
        {"{[()]}", true}, {"([)]", false}, {"((", false}, {"", true}, {")(", false}};
    cout << boolalpha;
    for (auto& [s, exp] : tests)
        cout << "\"" << s << "\": expected " << exp << " vs got " << isBalanced(s) << "\n";
    return 0;
}
