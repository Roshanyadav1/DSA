// #96 Next greater element
// Approach: scan right to left with a monotonic stack (values decrease from bottom to top)
//           holding candidate values. Pop everything <= a[i] (they can never be the answer for anyone
//           to the left of i, because a[i] is closer and at least as big). The top is the answer.
// Time    : O(n) - each element is pushed and popped at most once
// Space   : O(n)
#include <bits/stdc++.h>
using namespace std;

vector<int> nextGreater(const vector<int>& a) {
    int n = a.size();
    vector<int> res(n, -1);
    stack<int> st;   // values to the right of i, strictly decreasing from bottom to top
    for (int i = n - 1; i >= 0; i--) {
        while (!st.empty() && st.top() <= a[i]) st.pop();
        if (!st.empty()) res[i] = st.top();
        st.push(a[i]);
    }
    return res;
}

string show(const vector<int>& v) {
    string s = "[";
    for (size_t i = 0; i < v.size(); i++) s += (i ? "," : "") + to_string(v[i]);
    return s + "]";
}

int main() {
    cout << "[4,5,2,25]:  expected [5,25,25,-1] vs got " << show(nextGreater({4, 5, 2, 25})) << "\n";
    cout << "[13,7,6,12]: expected [-1,12,12,-1] vs got " << show(nextGreater({13, 7, 6, 12})) << "\n";
    return 0;
}
