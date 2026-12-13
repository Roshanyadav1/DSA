// #103 Circular queue implementation
// Approach: fixed array of size k, `head` index and `count`. The tail slot is computed as
//           (head + count) % k, so indices wrap around and no slot is ever wasted.
// Time    : O(1) for every operation
// Space   : O(k)
public class Solution {
    static class MyCircularQueue {
        private final int[] a;
        private int head = 0;    // index of the front element
        private int count = 0;   // number of elements stored

        MyCircularQueue(int k) { a = new int[k]; }

        boolean enQueue(int x) {
            if (isFull()) return false;
            a[(head + count) % a.length] = x;   // next free slot, wrapping around
            count++;
            return true;
        }
        boolean deQueue() {
            if (isEmpty()) return false;
            head = (head + 1) % a.length;       // front moves forward, wrapping around
            count--;
            return true;
        }
        int front() { return isEmpty() ? -1 : a[head]; }
        int rear() { return isEmpty() ? -1 : a[(head + count - 1) % a.length]; }
        boolean isEmpty() { return count == 0; }
        boolean isFull() { return count == a.length; }
    }

    public static void main(String[] args) {
        MyCircularQueue q = new MyCircularQueue(3);
        System.out.println("enQueue(1): expected true vs got " + q.enQueue(1));
        System.out.println("enQueue(2): expected true vs got " + q.enQueue(2));
        System.out.println("enQueue(3): expected true vs got " + q.enQueue(3));
        System.out.println("enQueue(4): expected false vs got " + q.enQueue(4));
        System.out.println("Rear():     expected 3 vs got " + q.rear());
        System.out.println("isFull():   expected true vs got " + q.isFull());
        System.out.println("deQueue():  expected true vs got " + q.deQueue());
        System.out.println("enQueue(4): expected true vs got " + q.enQueue(4));
        System.out.println("Rear():     expected 4 vs got " + q.rear());
        System.out.println("Front():    expected 2 vs got " + q.front());
    }
}
