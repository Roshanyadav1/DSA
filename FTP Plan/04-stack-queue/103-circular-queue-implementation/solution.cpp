// #103 Circular queue implementation
// Approach: fixed array of size k, `head` index and `count`. The tail slot is computed as
//           (head + count) % k, so indices wrap around and no slot is ever wasted.
// Time    : O(1) for every operation
// Space   : O(k)
#include <bits/stdc++.h>
using namespace std;

class MyCircularQueue {
    vector<int> a;
    int head = 0;    // index of the front element
    int count = 0;   // number of elements stored
public:
    explicit MyCircularQueue(int k) : a(k) {}

    bool enQueue(int x) {
        if (isFull()) return false;
        a[(head + count) % a.size()] = x;   // next free slot, wrapping around
        count++;
        return true;
    }
    bool deQueue() {
        if (isEmpty()) return false;
        head = (head + 1) % a.size();       // front moves forward, wrapping around
        count--;
        return true;
    }
    int Front() { return isEmpty() ? -1 : a[head]; }
    int Rear() { return isEmpty() ? -1 : a[(head + count - 1) % a.size()]; }
    bool isEmpty() { return count == 0; }
    bool isFull() { return count == (int)a.size(); }
};

int main() {
    MyCircularQueue q(3);
    cout << boolalpha;
    cout << "enQueue(1): expected true vs got " << q.enQueue(1) << "\n";
    cout << "enQueue(2): expected true vs got " << q.enQueue(2) << "\n";
    cout << "enQueue(3): expected true vs got " << q.enQueue(3) << "\n";
    cout << "enQueue(4): expected false vs got " << q.enQueue(4) << "\n";
    cout << "Rear():     expected 3 vs got " << q.Rear() << "\n";
    cout << "isFull():   expected true vs got " << q.isFull() << "\n";
    cout << "deQueue():  expected true vs got " << q.deQueue() << "\n";
    cout << "enQueue(4): expected true vs got " << q.enQueue(4) << "\n";
    cout << "Rear():     expected 4 vs got " << q.Rear() << "\n";
    cout << "Front():    expected 2 vs got " << q.Front() << "\n";
    return 0;
}
