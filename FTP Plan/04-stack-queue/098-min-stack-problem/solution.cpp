// #98 Min stack problem
// Approach: each stack entry stores (value, minimum of this element and everything below it).
//           That minimum never changes while the element is on the stack, so getMin = top.second.
// Time    : O(1) for push, pop, top, getMin
// Space   : O(n)
#include <bits/stdc++.h>
using namespace std;

class MinStack {
    stack<pair<int, int>> st;   // first = value, second = min up to this element
public:
    void push(int val) {
        int m = st.empty() ? val : min(val, st.top().second);
        st.push({val, m});
    }
    void pop() { st.pop(); }                 // previous min is restored automatically
    int top() { return st.top().first; }
    int getMin() { return st.top().second; }
};

int main() {
    MinStack ms;
    ms.push(-2);
    ms.push(0);
    ms.push(-3);
    cout << "getMin(): expected -3 vs got " << ms.getMin() << "\n";
    ms.pop();
    cout << "top():    expected 0 vs got " << ms.top() << "\n";
    cout << "getMin(): expected -2 vs got " << ms.getMin() << "\n";

    MinStack dup;   // duplicate minimums must survive popping one copy
    dup.push(5);
    dup.push(5);
    dup.pop();
    cout << "getMin() after dup pop: expected 5 vs got " << dup.getMin() << "\n";
    return 0;
}
