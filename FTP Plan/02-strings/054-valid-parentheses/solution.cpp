// #54 Valid Parentheses
// Approach: stack of openers; every closer must match the most recent opener.
// Time: O(n)   Space: O(n)
#include <bits/stdc++.h>
using namespace std;

bool isValid(const string& s) {
    if (s.size() % 2 == 1) return false;   // odd length can never be fully paired
    stack<char> st;
    for (char c : s) {
        if (c == '(' || c == '[' || c == '{') {
            st.push(c);
        } else {
            if (st.empty()) return false;  // closer with nothing to close
            char open = st.top();
            st.pop();
            if ((c == ')' && open != '(') || (c == ']' && open != '[') || (c == '}' && open != '{'))
                return false;              // wrong type for the most recent opener
        }
    }
    return st.empty();                     // leftover openers => invalid
}

int main() {
    cout << boolalpha;
    vector<pair<string, bool>> tests = {
        {"()[]{}", true}, {"{[()]}", true}, {"([)]", false}, {"(((", false}, {")(", false}};
    for (auto& [s, expected] : tests)
        cout << "\"" << s << "\": expected " << expected << " vs got " << isValid(s) << "\n";
    return 0;
}
