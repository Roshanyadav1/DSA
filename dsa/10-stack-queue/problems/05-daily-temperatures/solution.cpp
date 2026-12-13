// Problem : Daily Temperatures (LeetCode 739)
// Approach: Monotonic decreasing stack of INDICES; when a warmer day arrives,
//           pop the waiting days and record the index distance.
// Time    : O(n)  - every index pushed once, popped at most once
// Space   : O(n)  - the stack
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<int> dailyTemperatures(const vector<int>& temperatures) {
        int n = temperatures.size();
        vector<int> ans(n, 0);             // default 0 = no warmer day
        stack<int> st;                     // indices with strictly decreasing temperatures
        for (int i = 0; i < n; i++) {
            // today is warmer than the waiting day on top -> its wait ends today
            while (!st.empty() && temperatures[i] > temperatures[st.top()]) {
                int j = st.top();
                st.pop();
                ans[j] = i - j;            // number of days waited
            }
            st.push(i);                    // today waits for its own warmer day
        }
        return ans;
    }
};

void print(const vector<int>& v) {
    cout << "[";
    for (size_t i = 0; i < v.size(); i++) cout << v[i] << (i + 1 < v.size() ? "," : "");
    cout << "]\n";
}

int main() {
    Solution sol;
    print(sol.dailyTemperatures({73, 74, 75, 71, 69, 72, 76, 73}));  // [1,1,4,2,1,1,0,0]
    print(sol.dailyTemperatures({30, 40, 50, 60}));                  // [1,1,1,0]
    print(sol.dailyTemperatures({30, 60, 90}));                      // [1,1,0]
    return 0;
}
