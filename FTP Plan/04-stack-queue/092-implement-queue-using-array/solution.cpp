// #92 Implement queue using array
// Approach: array + two indices. `front` = index of the first element, `rear` = index where the
//           next element is written. enqueue writes arr[rear++], dequeue reads arr[front++].
//           (Linear version: slots before `front` are wasted; see #103 for the circular fix.)
// Time    : O(1) per operation
// Space   : O(capacity)
#include <bits/stdc++.h>
using namespace std;

class ArrayQueue {
    vector<int> arr;
    int front = 0;   // first valid element
    int rear = 0;    // one past the last valid element
public:
    explicit ArrayQueue(int capacity) : arr(capacity) {}

    bool enqueue(int x) {
        if (rear == (int)arr.size()) return false;   // no room at the back
        arr[rear++] = x;
        return true;
    }
    int dequeue() {
        if (isEmpty()) return -1;                    // underflow sentinel
        int x = arr[front++];
        if (front == rear) front = rear = 0;         // queue became empty: reuse the array from 0
        return x;
    }
    int peek() const { return isEmpty() ? -1 : arr[front]; }
    int size() const { return rear - front; }
    bool isEmpty() const { return front == rear; }
};

int main() {
    ArrayQueue q(5);
    q.enqueue(1);
    q.enqueue(2);
    q.enqueue(3);
    cout << boolalpha;
    cout << "dequeue(): expected 1 vs got " << q.dequeue() << "\n";
    cout << "peek():    expected 2 vs got " << q.peek() << "\n";
    cout << "size():    expected 2 vs got " << q.size() << "\n";
    q.dequeue();
    q.dequeue();
    cout << "isEmpty(): expected true vs got " << q.isEmpty() << "\n";
    cout << "dequeue() on empty: expected -1 vs got " << q.dequeue() << "\n";
    return 0;
}
