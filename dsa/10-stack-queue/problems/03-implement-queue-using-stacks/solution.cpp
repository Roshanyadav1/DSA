// Problem : Implement Queue using Stacks (LeetCode 232)
// Approach: 'in' stack takes pushes, 'out' stack serves pops; transfer lazily
//           (only when 'out' is empty) so the oldest element is on top of 'out'.
// Time    : push O(1), pop/peek amortized O(1), empty O(1)
// Space   : O(n)
#include <bits/stdc++.h>
using namespace std;

class MyQueue {
    stack<int> in, out;

    // move everything from 'in' to 'out' ONLY if 'out' is empty (preserves FIFO order)
    void transferIfNeeded() {
        if (out.empty()) {
            while (!in.empty()) {
                out.push(in.top());
                in.pop();
            }
        }
    }

public:
    MyQueue() {}

    void push(int x) { in.push(x); }

    int pop() {
        transferIfNeeded();
        int front = out.top();     // oldest element is on top of 'out'
        out.pop();
        return front;
    }

    int peek() {
        transferIfNeeded();
        return out.top();
    }

    bool empty() { return in.empty() && out.empty(); }
};

int main() {
    cout << boolalpha;

    // Example 1
    MyQueue q;
    q.push(1);
    q.push(2);
    cout << "peek()  = " << q.peek() << "\n";   // 1
    cout << "pop()   = " << q.pop() << "\n";    // 1
    cout << "empty() = " << q.empty() << "\n";  // false

    // Example 2: interleaved operations
    MyQueue q2;
    q2.push(1);
    q2.push(2);
    cout << "pop()   = " << q2.pop() << "\n";   // 1
    q2.push(3);
    cout << "pop()   = " << q2.pop() << "\n";   // 2
    cout << "pop()   = " << q2.pop() << "\n";   // 3
    cout << "empty() = " << q2.empty() << "\n"; // true
    return 0;
}
