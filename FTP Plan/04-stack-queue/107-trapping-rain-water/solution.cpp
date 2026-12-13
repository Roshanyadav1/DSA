// #107 Trapping rain water (stack method)
// Approach: monotonic decreasing stack of indices. When height[i] is taller than the top, the
//           popped bar is a "floor" bounded by the new top (left wall) and i (right wall).
//           Add the horizontal layer: width * (min(leftWall, rightWall) - floor).
// Time    : O(n) - each index pushed/popped once
// Space   : O(n) for the stack
#include <bits/stdc++.h>
using namespace std;

int trap(const vector<int>& h) {
    stack<int> st;   // indices with non-increasing heights
    int water = 0;
    for (int i = 0; i < (int)h.size(); i++) {
        while (!st.empty() && h[i] > h[st.top()]) {
            int floor = h[st.top()];
            st.pop();
            if (st.empty()) break;                         // no left wall: water spills out
            int left = st.top();
            int width = i - left - 1;
            int bounded = min(h[left], h[i]) - floor;      // height of this water layer
            water += width * bounded;
        }
        st.push(i);
    }
    return water;
}

int main() {
    cout << "[4,2,0,3,2,5]: expected 9 vs got " << trap({4, 2, 0, 3, 2, 5}) << "\n";
    cout << "[0,1,0,2,1,0,1,3,2,1,2,1]: expected 6 vs got "
         << trap({0, 1, 0, 2, 1, 0, 1, 3, 2, 1, 2, 1}) << "\n";
    return 0;
}
