// #245 Daily Temperatures Problem
// Approach: Monotonic (decreasing) stack of indices still waiting for a warmer day. When today
//           is warmer than the top, today answers it: ans[top] = i - top. Then push today.
// Time    : O(n) (each index pushed and popped at most once)
// Space   : O(n)
#include <bits/stdc++.h>
using namespace std;

vector<int> dailyTemperatures(const vector<int>& t) {
    int n = (int)t.size();
    vector<int> ans(n, 0), st;                 // st holds indices, temps decreasing
    for (int i = 0; i < n; i++) {
        while (!st.empty() && t[i] > t[st.back()]) {   // strictly warmer resolves waiting days
            ans[st.back()] = i - st.back();
            st.pop_back();
        }
        st.push_back(i);
    }
    return ans;                                // leftovers keep 0 (no warmer day)
}

string show(const vector<int>& v) {
    string s = "[";
    for (size_t i = 0; i < v.size(); i++) s += (i ? "," : "") + to_string(v[i]);
    return s + "]";
}

int main() {
    cout << "expected [1,1,4,2,1,1,0,0] vs got " << show(dailyTemperatures({73, 74, 75, 71, 69, 72, 76, 73})) << "\n";
    cout << "expected [1,1,1,0]         vs got " << show(dailyTemperatures({30, 40, 50, 60})) << "\n";
    cout << "expected [0,0,0]           vs got " << show(dailyTemperatures({50, 50, 40})) << "\n";
    return 0;
}
