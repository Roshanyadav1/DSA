// #94 Implement queue using stacks
// Approach: two stacks. `in` receives pushes; `out` serves pops/peeks. When `out` is empty,
//           pour all of `in` into `out`, which reverses the order so the oldest is on top.
// Time    : push O(1); pop/peek amortized O(1) (each element moves at most once)
// Space   : O(n)
#include <bits/stdc++.h>
using namespace std;

class MyQueue {
    stack<int> in, out;
    void transfer() {
        if (!out.empty()) return;          // only refill when out is exhausted
        while (!in.empty()) {
            out.push(in.top());
            in.pop();
        }
    }
public:
    void push(int x) { in.push(x); }
    int pop() {
        transfer();
        int x = out.top();
        out.pop();
        return x;
    }
    int peek() {
        transfer();
        return out.top();
    }
    bool empty() { return in.empty() && out.empty(); }
};

int main() {
    MyQueue q;
    q.push(1);
    q.push(2);
    cout << boolalpha;
    cout << "peek():  expected 1 vs got " << q.peek() << "\n";
    cout << "pop():   expected 1 vs got " << q.pop() << "\n";
    cout << "empty(): expected false vs got " << q.empty() << "\n";
    q.push(3);
    cout << "pop():   expected 2 vs got " << q.pop() << "\n";
    cout << "pop():   expected 3 vs got " << q.pop() << "\n";
    cout << "empty(): expected true vs got " << q.empty() << "\n";
    return 0;
}
