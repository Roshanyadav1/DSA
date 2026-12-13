// Problem : Valid Parentheses (LeetCode 20)
// Approach: Stack of opening brackets; every closer must match the most recent opener.
// Time    : O(n)   - each character is pushed/popped at most once
// Space   : O(n)   - stack can hold all characters in the worst case
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    bool isValid(const string& s) {
        if (s.size() % 2 == 1) return false;          // odd length can never be fully paired
        stack<char> st;
        for (char c : s) {
            if (c == '(' || c == '[' || c == '{') {
                st.push(c);                           // opener: wait for its closer
            } else {
                if (st.empty()) return false;         // closer with nothing to close
                char open = st.top();
                st.pop();
                // the closer must be the partner of the most recent opener
                if ((c == ')' && open != '(') ||
                    (c == ']' && open != '[') ||
                    (c == '}' && open != '{'))
                    return false;
            }
        }
        return st.empty();                            // leftover openers => invalid
    }
};

int main() {
    Solution sol;
    vector<string> tests = {"()[]{}", "{[()]}", "([)]", "(((", ")(", "()"};
    for (const string& s : tests) {
        cout << "s = \"" << s << "\" -> " << (sol.isValid(s) ? "true" : "false") << "\n";
    }
    // Expected: true, true, false, false, false, true
    return 0;
}
