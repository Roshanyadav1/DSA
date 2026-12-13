// #97 Stock span problem
// Approach: monotonic stack of indices with strictly decreasing prices. For day i, pop all days
//           with price <= price[i]; the remaining top is the previous greater day `p`, so
//           span = i - p (or i + 1 if the stack is empty).
// Time    : O(n) - each index pushed/popped once
// Space   : O(n)
#include <bits/stdc++.h>
using namespace std;

vector<int> stockSpan(const vector<int>& price) {
    int n = price.size();
    vector<int> span(n);
    stack<int> st;   // indices of days that are still "previous greater" candidates
    for (int i = 0; i < n; i++) {
        while (!st.empty() && price[st.top()] <= price[i]) st.pop();
        span[i] = st.empty() ? i + 1 : i - st.top();   // distance to previous greater day
        st.push(i);
    }
    return span;
}

string show(const vector<int>& v) {
    string s = "[";
    for (size_t i = 0; i < v.size(); i++) s += (i ? "," : "") + to_string(v[i]);
    return s + "]";
}

int main() {
    cout << "expected [1,1,1,2,1,4,6] vs got "
         << show(stockSpan({100, 80, 60, 70, 60, 75, 85})) << "\n";
    cout << "expected [1,2,3] vs got " << show(stockSpan({10, 20, 30})) << "\n";
    return 0;
}
