// #93 Implement stack using queues
// Approach: one queue. After pushing x at the back, rotate the previous n-1 elements behind it,
//           so x moves to the front. The queue front is then always the stack top.
// Time    : push O(n), pop/top/empty O(1)
// Space   : O(n)
#include <bits/stdc++.h>
using namespace std;

class MyStack {
    queue<int> q;
public:
    void push(int x) {
        q.push(x);
        // move every older element behind x -> x becomes the front (the "top")
        for (int i = 0; i + 1 < (int)q.size(); i++) {
            q.push(q.front());
            q.pop();
        }
    }
    int pop() {
        int x = q.front();
        q.pop();
        return x;
    }
    int top() { return q.front(); }
    bool empty() { return q.empty(); }
};

int main() {
    MyStack st;
    st.push(1);
    st.push(2);
    st.push(3);
    cout << boolalpha;
    cout << "top():   expected 3 vs got " << st.top() << "\n";
    cout << "pop():   expected 3 vs got " << st.pop() << "\n";
    cout << "pop():   expected 2 vs got " << st.pop() << "\n";
    cout << "empty(): expected false vs got " << st.empty() << "\n";
    cout << "pop():   expected 1 vs got " << st.pop() << "\n";
    cout << "empty(): expected true vs got " << st.empty() << "\n";
    return 0;
}
