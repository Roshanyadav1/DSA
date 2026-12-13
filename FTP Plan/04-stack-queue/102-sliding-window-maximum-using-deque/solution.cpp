// #102 Sliding window maximum using deque
// Approach: deque of indices whose values are strictly decreasing front -> back.
//           For each i: drop the front if it left the window, pop smaller values from the back
//           (they can never be a max while a[i] is in the window), push i. Front = window max.
// Time    : O(n) - each index enters and leaves the deque once
// Space   : O(k) for the deque
#include <bits/stdc++.h>
using namespace std;

vector<int> maxSlidingWindow(const vector<int>& a, int k) {
    deque<int> dq;
    vector<int> res;
    for (int i = 0; i < (int)a.size(); i++) {
        if (!dq.empty() && dq.front() <= i - k) dq.pop_front();   // out of window [i-k+1, i]
        while (!dq.empty() && a[dq.back()] <= a[i]) dq.pop_back(); // dominated by a[i]
        dq.push_back(i);
        if (i >= k - 1) res.push_back(a[dq.front()]);             // first full window at i=k-1
    }
    return res;
}

string show(const vector<int>& v) {
    string s = "[";
    for (size_t i = 0; i < v.size(); i++) s += (i ? "," : "") + to_string(v[i]);
    return s + "]";
}

int main() {
    cout << "k=3: expected [3,3,5,5,6,7] vs got "
         << show(maxSlidingWindow({1, 3, -1, -3, 5, 3, 6, 7}, 3)) << "\n";
    cout << "k=1: expected [1] vs got " << show(maxSlidingWindow({1}, 1)) << "\n";
    return 0;
}
