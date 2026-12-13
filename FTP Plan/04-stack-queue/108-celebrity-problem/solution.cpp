// #108 Celebrity problem
// Approach: elimination with a stack. Push everyone; repeatedly pop two people a, b.
//           If a knows b, a is not a celebrity (push b); otherwise b is not (push a).
//           The last person is the only candidate: verify their row is all 0 and column all 1.
// Time    : O(n) knows() calls for elimination + O(n) for verification
// Space   : O(n) for the stack
#include <bits/stdc++.h>
using namespace std;

int celebrity(const vector<vector<int>>& M) {
    int n = M.size();
    stack<int> st;
    for (int i = 0; i < n; i++) st.push(i);
    while (st.size() > 1) {
        int a = st.top(); st.pop();
        int b = st.top(); st.pop();
        st.push(M[a][b] ? b : a);   // whoever is "known by" or "doesn't know" survives
    }
    int c = st.top();
    for (int i = 0; i < n; i++) {
        if (i == c) continue;
        if (M[c][i] || !M[i][c]) return -1;   // c knows someone, or someone doesn't know c
    }
    return c;
}

int main() {
    cout << "3x3: expected 1 vs got " << celebrity({{0, 1, 0}, {0, 0, 0}, {0, 1, 0}}) << "\n";
    cout << "2x2: expected -1 vs got " << celebrity({{0, 1}, {1, 0}}) << "\n";
    cout << "1x1: expected 0 vs got " << celebrity({{0}}) << "\n";
    return 0;
}
