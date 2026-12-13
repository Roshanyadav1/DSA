// #107 Trapping rain water (stack method)
// Approach: monotonic decreasing stack of indices. When height[i] is taller than the top, the
//           popped bar is a "floor" bounded by the new top (left wall) and i (right wall).
//           Add the horizontal layer: width * (min(leftWall, rightWall) - floor).
// Time    : O(n) - each index pushed/popped once
// Space   : O(n) for the stack
import java.util.ArrayDeque;
import java.util.Deque;

public class Solution {
    static int trap(int[] h) {
        Deque<Integer> st = new ArrayDeque<>();   // indices with non-increasing heights
        int water = 0;
        for (int i = 0; i < h.length; i++) {
            while (!st.isEmpty() && h[i] > h[st.peek()]) {
                int floor = h[st.pop()];
                if (st.isEmpty()) break;                           // no left wall: water spills out
                int left = st.peek();
                int width = i - left - 1;
                int bounded = Math.min(h[left], h[i]) - floor;     // height of this water layer
                water += width * bounded;
            }
            st.push(i);
        }
        return water;
    }

    public static void main(String[] args) {
        System.out.println("[4,2,0,3,2,5]: expected 9 vs got " + trap(new int[]{4, 2, 0, 3, 2, 5}));
        System.out.println("[0,1,0,2,1,0,1,3,2,1,2,1]: expected 6 vs got "
                + trap(new int[]{0, 1, 0, 2, 1, 0, 1, 3, 2, 1, 2, 1}));
    }
}
