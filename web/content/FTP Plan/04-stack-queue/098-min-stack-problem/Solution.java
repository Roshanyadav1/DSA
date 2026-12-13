// #98 Min stack problem
// Approach: each stack entry stores (value, minimum of this element and everything below it).
//           That minimum never changes while the element is on the stack, so getMin = top.min.
// Time    : O(1) for push, pop, top, getMin
// Space   : O(n)
import java.util.ArrayDeque;
import java.util.Deque;

public class Solution {
    static class MinStack {
        // value plus the min up to (and including) this element
        private record Entry(int value, int min) {}
        private final Deque<Entry> st = new ArrayDeque<>();

        void push(int val) {
            int m = st.isEmpty() ? val : Math.min(val, st.peek().min());
            st.push(new Entry(val, m));
        }
        void pop() { st.pop(); }                 // previous min is restored automatically
        int top() { return st.peek().value(); }
        int getMin() { return st.peek().min(); }
    }

    public static void main(String[] args) {
        MinStack ms = new MinStack();
        ms.push(-2);
        ms.push(0);
        ms.push(-3);
        System.out.println("getMin(): expected -3 vs got " + ms.getMin());
        ms.pop();
        System.out.println("top():    expected 0 vs got " + ms.top());
        System.out.println("getMin(): expected -2 vs got " + ms.getMin());

        MinStack dup = new MinStack();   // duplicate minimums must survive popping one copy
        dup.push(5);
        dup.push(5);
        dup.pop();
        System.out.println("getMin() after dup pop: expected 5 vs got " + dup.getMin());
    }
}
