// #94 Implement queue using stacks
// Approach: two stacks. `in` receives pushes; `out` serves pops/peeks. When `out` is empty,
//           pour all of `in` into `out`, which reverses the order so the oldest is on top.
// Time    : push O(1); pop/peek amortized O(1) (each element moves at most once)
// Space   : O(n)
import java.util.ArrayDeque;
import java.util.Deque;

public class Solution {
    static class MyQueue {
        private final Deque<Integer> in = new ArrayDeque<>();    // used as a stack
        private final Deque<Integer> out = new ArrayDeque<>();   // used as a stack

        private void transfer() {
            if (!out.isEmpty()) return;        // only refill when out is exhausted
            while (!in.isEmpty()) {
                out.push(in.pop());
            }
        }
        void push(int x) { in.push(x); }
        int pop() {
            transfer();
            return out.pop();
        }
        int peek() {
            transfer();
            return out.peek();
        }
        boolean empty() { return in.isEmpty() && out.isEmpty(); }
    }

    public static void main(String[] args) {
        MyQueue q = new MyQueue();
        q.push(1);
        q.push(2);
        System.out.println("peek():  expected 1 vs got " + q.peek());
        System.out.println("pop():   expected 1 vs got " + q.pop());
        System.out.println("empty(): expected false vs got " + q.empty());
        q.push(3);
        System.out.println("pop():   expected 2 vs got " + q.pop());
        System.out.println("pop():   expected 3 vs got " + q.pop());
        System.out.println("empty(): expected true vs got " + q.empty());
    }
}
