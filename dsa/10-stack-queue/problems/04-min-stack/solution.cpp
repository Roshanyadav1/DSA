// Problem : Min Stack (LeetCode 155)
// Approach: Each stack entry stores (value, minimum of the stack up to and including it).
// Time    : O(1) for push, pop, top, getMin
// Space   : O(n)
#include <bits/stdc++.h>
using namespace std;

class MinStack {
    stack<pair<int, int>> st;   // first = value, second = min of this element and all below it
public:
    MinStack() {}

    void push(int val) {
        // new min = smaller of val and the min that was valid before this push
        int m = st.empty() ? val : min(val, st.top().second);
        st.push({val, m});
    }

    void pop() { st.pop(); }                      // the min "below" is restored automatically

    int top() { return st.top().first; }

    int getMin() { return st.top().second; }      // min is cached at the top
};

int main() {
    // Example 1
    MinStack ms;
    ms.push(-2);
    ms.push(0);
    ms.push(-3);
    cout << "getMin() = " << ms.getMin() << "\n";   // -3
    ms.pop();
    cout << "top()    = " << ms.top() << "\n";      // 0
    cout << "getMin() = " << ms.getMin() << "\n";   // -2

    // Example 2: duplicate minimums
    MinStack ms2;
    ms2.push(5);
    ms2.push(5);
    ms2.push(7);
    cout << "getMin() = " << ms2.getMin() << "\n";  // 5
    ms2.pop();
    ms2.pop();
    cout << "getMin() = " << ms2.getMin() << "\n";  // 5
    return 0;
}
