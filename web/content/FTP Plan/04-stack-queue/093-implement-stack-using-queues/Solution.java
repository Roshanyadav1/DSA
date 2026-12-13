// #93 Implement stack using queues
// Approach: one queue. After pushing x at the back, rotate the previous n-1 elements behind it,
//           so x moves to the front. The queue front is then always the stack top.
// Time    : push O(n), pop/top/empty O(1)
// Space   : O(n)
import java.util.ArrayDeque;
import java.util.Queue;

public class Solution {
    static class MyStack {
        private final Queue<Integer> q = new ArrayDeque<>();

        void push(int x) {
            q.add(x);
            // move every older element behind x -> x becomes the front (the "top")
            for (int i = 0; i + 1 < q.size(); i++) {
                q.add(q.remove());
            }
        }
        int pop() { return q.remove(); }
        int top() { return q.element(); }
        boolean empty() { return q.isEmpty(); }
    }

    public static void main(String[] args) {
        MyStack st = new MyStack();
        st.push(1);
        st.push(2);
        st.push(3);
        System.out.println("top():   expected 3 vs got " + st.top());
        System.out.println("pop():   expected 3 vs got " + st.pop());
        System.out.println("pop():   expected 2 vs got " + st.pop());
        System.out.println("empty(): expected false vs got " + st.empty());
        System.out.println("pop():   expected 1 vs got " + st.pop());
        System.out.println("empty(): expected true vs got " + st.empty());
    }
}
