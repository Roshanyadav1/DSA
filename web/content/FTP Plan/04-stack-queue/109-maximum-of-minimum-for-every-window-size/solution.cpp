// #109 Maximum of minimum for every window size
// Approach: for every a[i], find the largest window in which it is the minimum using
//           previous-smaller (L) and next-smaller (R) indices: len = R - L - 1.
//           ans[len] = max(ans[len], a[i]). An element that is min of a window of size len is
//           also >= min of some window of every smaller size, so finally
//           ans[k] = max(ans[k], ans[k+1]) from right to left.
// Time    : O(n) - two monotonic-stack passes + one fill pass
// Space   : O(n)
#include <bits/stdc++.h>
using namespace std;

vector<int> maxOfMin(const vector<int>& a) {
    int n = a.size();
    vector<int> L(n, -1), R(n, n);
    stack<int> st;
    for (int i = 0; i < n; i++) {                       // previous strictly smaller
        while (!st.empty() && a[st.top()] >= a[i]) st.pop();
        if (!st.empty()) L[i] = st.top();
        st.push(i);
    }
    while (!st.empty()) st.pop();
    for (int i = n - 1; i >= 0; i--) {                  // next strictly smaller
        while (!st.empty() && a[st.top()] >= a[i]) st.pop();
        if (!st.empty()) R[i] = st.top();
        st.push(i);
    }
    vector<int> ans(n + 2, INT_MIN);                    // ans[len], 1-indexed
    for (int i = 0; i < n; i++) {
        int len = R[i] - L[i] - 1;
        ans[len] = max(ans[len], a[i]);
    }
    for (int len = n - 1; len >= 1; len--) ans[len] = max(ans[len], ans[len + 1]);
    return vector<int>(ans.begin() + 1, ans.begin() + n + 1);
}

string show(const vector<int>& v) {
    string s = "[";
    for (size_t i = 0; i < v.size(); i++) s += (i ? "," : "") + to_string(v[i]);
    return s + "]";
}

int main() {
    cout << "expected [70,30,20,10,10,10,10] vs got "
         << show(maxOfMin({10, 20, 30, 50, 10, 70, 30})) << "\n";
    cout << "expected [3,2,1] vs got " << show(maxOfMin({1, 2, 3})) << "\n";
    return 0;
}
