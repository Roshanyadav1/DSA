// Problem : Next Greater Element I (LeetCode 496)
// Approach: Monotonic decreasing stack over nums2, answers stored in a hashmap.
// Time    : O(n + m)  - each nums2 element pushed/popped once, O(1) lookups for nums1
// Space   : O(n)      - stack + hashmap
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<int> nextGreaterElement(const vector<int>& nums1, const vector<int>& nums2) {
        unordered_map<int, int> nge;      // value -> its next greater element in nums2
        stack<int> st;                    // values still waiting for a greater element (decreasing)
        for (int x : nums2) {
            // x is the first greater element for every smaller value waiting on the stack
            while (!st.empty() && st.top() < x) {
                nge[st.top()] = x;
                st.pop();
            }
            st.push(x);                   // x now waits for its own answer
        }
        while (!st.empty()) {             // nothing greater ever came for these
            nge[st.top()] = -1;
            st.pop();
        }
        vector<int> ans;
        for (int v : nums1) ans.push_back(nge[v]);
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
    print(sol.nextGreaterElement({4, 1, 2}, {1, 3, 4, 2}));   // expected [-1,3,-1]
    print(sol.nextGreaterElement({2, 4}, {1, 2, 3, 4}));      // expected [3,-1]
    return 0;
}
