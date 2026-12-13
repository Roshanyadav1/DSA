// #110 Design stack with O(1) middle element retrieval
// Approach: doubly linked list (top = head) + a `mid` pointer + size n.
//           Middle = element at 1-based position (n+1)/2 counted from the BOTTOM.
//           push: if old n is even, mid moves one step up.  pop: if old n is odd, mid moves down.
//           deleteMiddle: if old n is odd new mid = mid.down, else new mid = mid.up.
// Time    : O(1) for push, pop, findMiddle, deleteMiddle
// Space   : O(n)
public class Solution {
    static class MiddleStack {
        private static final class Node {
            final int val;
            Node up;     // neighbour toward the top
            Node down;   // neighbour toward the bottom
            Node(int v) { val = v; }
        }

        private Node top = null;
        private Node mid = null;
        private int n = 0;

        void push(int x) {
            Node nd = new Node(x);
            nd.down = top;
            if (top != null) top.up = nd;
            top = nd;
            if (n == 0) mid = nd;
            else if (n % 2 == 0) mid = mid.up;   // (n+2)/2 = (n+1)/2 + 1 only when n is even
            n++;
        }

        int pop() {
            if (n == 0) return -1;
            Node old = top;
            int x = old.val;
            if (n == 1) mid = null;
            else if (n % 2 == 1) mid = mid.down; // (n-1+1)/2 = (n+1)/2 - 1 only when n is odd
            top = old.down;
            if (top != null) top.up = null;
            n--;
            return x;
        }

        int findMiddle() { return mid != null ? mid.val : -1; }

        int deleteMiddle() {
            if (n == 0) return -1;
            Node m = mid;
            int x = m.val;
            Node next = (n % 2 == 1) ? m.down : m.up;   // which neighbour becomes the middle
            if (m.up != null) m.up.down = m.down; else top = m.down;   // m was the top
            if (m.down != null) m.down.up = m.up;
            n--;
            mid = n > 0 ? next : null;
            return x;
        }
    }

    public static void main(String[] args) {
        MiddleStack st = new MiddleStack();
        for (int x : new int[]{11, 22, 33, 44, 55, 66, 77}) st.push(x);
        System.out.println("findMiddle():   expected 44 vs got " + st.findMiddle());
        System.out.println("pop():          expected 77 vs got " + st.pop());
        System.out.println("findMiddle():   expected 33 vs got " + st.findMiddle());
        System.out.println("pop():          expected 66 vs got " + st.pop());
        System.out.println("findMiddle():   expected 33 vs got " + st.findMiddle());
        System.out.println("deleteMiddle(): expected 33 vs got " + st.deleteMiddle());
        System.out.println("findMiddle():   expected 22 vs got " + st.findMiddle());
        System.out.println("pop():          expected 55 vs got " + st.pop());
        System.out.println("findMiddle():   expected 22 vs got " + st.findMiddle());
    }
}
