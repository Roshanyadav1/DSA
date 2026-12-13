// #110 Design stack with O(1) middle element retrieval
// Approach: doubly linked list (top = head) + a `mid` pointer + size n.
//           Middle = element at 1-based position (n+1)/2 counted from the BOTTOM.
//           push: if old n is even, mid moves one step up.  pop: if old n is odd, mid moves down.
//           deleteMiddle: if old n is odd new mid = mid->down, else new mid = mid->up.
// Time    : O(1) for push, pop, findMiddle, deleteMiddle
// Space   : O(n)
#include <bits/stdc++.h>
using namespace std;

class MiddleStack {
    struct Node {
        int val;
        Node* up = nullptr;     // neighbour toward the top
        Node* down = nullptr;   // neighbour toward the bottom
        explicit Node(int v) : val(v) {}
    };
    Node* top = nullptr;
    Node* mid = nullptr;
    int n = 0;
public:
    ~MiddleStack() { while (n) pop(); }

    void push(int x) {
        Node* nd = new Node(x);
        nd->down = top;
        if (top) top->up = nd;
        top = nd;
        if (n == 0) mid = nd;
        else if (n % 2 == 0) mid = mid->up;   // (n+2)/2 = (n+1)/2 + 1 only when n is even
        n++;
    }
    int pop() {
        if (n == 0) return -1;
        Node* old = top;
        int x = old->val;
        if (n == 1) mid = nullptr;
        else if (n % 2 == 1) mid = mid->down; // (n-1+1)/2 = (n+1)/2 - 1 only when n is odd
        top = old->down;
        if (top) top->up = nullptr;
        delete old;
        n--;
        return x;
    }
    int findMiddle() const { return mid ? mid->val : -1; }
    int deleteMiddle() {
        if (n == 0) return -1;
        Node* m = mid;
        int x = m->val;
        Node* next = (n % 2 == 1) ? m->down : m->up;   // which neighbour becomes the middle
        if (m->up) m->up->down = m->down; else top = m->down;   // m was the top
        if (m->down) m->down->up = m->up;
        delete m;
        n--;
        mid = n ? next : nullptr;
        return x;
    }
};

int main() {
    MiddleStack st;
    for (int x : {11, 22, 33, 44, 55, 66, 77}) st.push(x);
    cout << "findMiddle():   expected 44 vs got " << st.findMiddle() << "\n";
    cout << "pop():          expected 77 vs got " << st.pop() << "\n";
    cout << "findMiddle():   expected 33 vs got " << st.findMiddle() << "\n";
    cout << "pop():          expected 66 vs got " << st.pop() << "\n";
    cout << "findMiddle():   expected 33 vs got " << st.findMiddle() << "\n";
    cout << "deleteMiddle(): expected 33 vs got " << st.deleteMiddle() << "\n";
    cout << "findMiddle():   expected 22 vs got " << st.findMiddle() << "\n";
    cout << "pop():          expected 55 vs got " << st.pop() << "\n";
    cout << "findMiddle():   expected 22 vs got " << st.findMiddle() << "\n";
    return 0;
}
