// #101 Largest rectangle in histogram
// Approach: monotonic increasing stack of indices. When bar i is shorter than the top bar,
//           the top bar can no longer extend right: pop it and compute its rectangle using
//           right boundary i and left boundary = new stack top. A sentinel height 0 at i = n
//           flushes the stack at the end.
// Time    : O(n) - each index pushed/popped once
// Space   : O(n)
#include <bits/stdc++.h>
using namespace std;

long long largestRectangle(const vector<int>& h) {
    int n = h.size();
    stack<int> st;   // indices with increasing heights
    long long best = 0;
    for (int i = 0; i <= n; i++) {
        int cur = (i == n) ? 0 : h[i];                // sentinel 0 pops everything at the end
        while (!st.empty() && h[st.top()] >= cur) {
            int height = h[st.top()];
            st.pop();
            int left = st.empty() ? -1 : st.top();    // first shorter bar on the left
            long long width = i - left - 1;           // bars strictly between left and i
            best = max(best, height * width);
        }
        st.push(i);
    }
    return best;
}

int main() {
    cout << "[2,1,5,6,2,3]: expected 10 vs got " << largestRectangle({2, 1, 5, 6, 2, 3}) << "\n";
    cout << "[2,4]:         expected 4 vs got " << largestRectangle({2, 4}) << "\n";
    return 0;
}
