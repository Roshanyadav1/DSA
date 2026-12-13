// #91 Implement stack using array
// Approach: fixed-size array + `topIdx` (index of the top element, -1 when empty).
//           push writes at ++topIdx, pop reads at topIdx--. Overflow/underflow are reported.
// Time    : O(1) for push, pop, top, size, isEmpty
// Space   : O(capacity)
public class Solution {
    static class ArrayStack {
        private final int[] arr;   // storage, size fixed at construction
        private int topIdx = -1;   // -1 means the stack is empty

        ArrayStack(int capacity) { arr = new int[capacity]; }

        boolean push(int x) {
            if (topIdx + 1 == arr.length) return false;   // overflow
            arr[++topIdx] = x;
            return true;
        }
        int pop() {
            if (topIdx == -1) return -1;                  // underflow sentinel
            return arr[topIdx--];                         // the slot is simply "forgotten"
        }
        int top() { return topIdx == -1 ? -1 : arr[topIdx]; }
        int size() { return topIdx + 1; }
        boolean isEmpty() { return topIdx == -1; }
    }

    public static void main(String[] args) {
        ArrayStack st = new ArrayStack(3);
        st.push(10);
        st.push(20);
        st.push(30);
        System.out.println("push(40) on full: expected false vs got " + st.push(40));
        System.out.println("top():            expected 30 vs got " + st.top());
        System.out.println("pop():            expected 30 vs got " + st.pop());
        System.out.println("size():           expected 2 vs got " + st.size());
        System.out.println("isEmpty():        expected false vs got " + st.isEmpty());
        st.pop();
        st.pop();
        System.out.println("pop() on empty:   expected -1 vs got " + st.pop());
    }
}
