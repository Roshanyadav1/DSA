// #92 Implement queue using array
// Approach: array + two indices. `front` = index of the first element, `rear` = index where the
//           next element is written. enqueue writes arr[rear++], dequeue reads arr[front++].
//           (Linear version: slots before `front` are wasted; see #103 for the circular fix.)
// Time    : O(1) per operation
// Space   : O(capacity)
public class Solution {
    static class ArrayQueue {
        private final int[] arr;
        private int front = 0;   // first valid element
        private int rear = 0;    // one past the last valid element

        ArrayQueue(int capacity) { arr = new int[capacity]; }

        boolean enqueue(int x) {
            if (rear == arr.length) return false;   // no room at the back
            arr[rear++] = x;
            return true;
        }
        int dequeue() {
            if (isEmpty()) return -1;               // underflow sentinel
            int x = arr[front++];
            if (front == rear) front = rear = 0;    // queue became empty: reuse the array from 0
            return x;
        }
        int peek() { return isEmpty() ? -1 : arr[front]; }
        int size() { return rear - front; }
        boolean isEmpty() { return front == rear; }
    }

    public static void main(String[] args) {
        ArrayQueue q = new ArrayQueue(5);
        q.enqueue(1);
        q.enqueue(2);
        q.enqueue(3);
        System.out.println("dequeue(): expected 1 vs got " + q.dequeue());
        System.out.println("peek():    expected 2 vs got " + q.peek());
        System.out.println("size():    expected 2 vs got " + q.size());
        q.dequeue();
        q.dequeue();
        System.out.println("isEmpty(): expected true vs got " + q.isEmpty());
        System.out.println("dequeue() on empty: expected -1 vs got " + q.dequeue());
    }
}
