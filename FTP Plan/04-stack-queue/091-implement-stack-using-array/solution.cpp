// #91 Implement stack using array
// Approach: fixed-size array + `topIdx` (index of the top element, -1 when empty).
//           push writes at ++topIdx, pop reads at topIdx--. Overflow/underflow are reported.
// Time    : O(1) for push, pop, top, size, isEmpty
// Space   : O(capacity)
#include <bits/stdc++.h>
using namespace std;

class ArrayStack {
    vector<int> arr;   // storage, size fixed at construction
    int topIdx = -1;   // -1 means the stack is empty
public:
    explicit ArrayStack(int capacity) : arr(capacity) {}

    bool push(int x) {
        if (topIdx + 1 == (int)arr.size()) return false;   // overflow
        arr[++topIdx] = x;
        return true;
    }
    int pop() {
        if (topIdx == -1) return -1;                       // underflow sentinel
        return arr[topIdx--];                              // the slot is simply "forgotten"
    }
    int top() const { return topIdx == -1 ? -1 : arr[topIdx]; }
    int size() const { return topIdx + 1; }
    bool isEmpty() const { return topIdx == -1; }
};

int main() {
    ArrayStack st(3);
    st.push(10);
    st.push(20);
    st.push(30);
    cout << boolalpha;
    cout << "push(40) on full: expected false vs got " << st.push(40) << "\n";
    cout << "top():            expected 30 vs got " << st.top() << "\n";
    cout << "pop():            expected 30 vs got " << st.pop() << "\n";
    cout << "size():           expected 2 vs got " << st.size() << "\n";
    cout << "isEmpty():        expected false vs got " << st.isEmpty() << "\n";
    st.pop();
    st.pop();
    cout << "pop() on empty:   expected -1 vs got " << st.pop() << "\n";
    return 0;
}
