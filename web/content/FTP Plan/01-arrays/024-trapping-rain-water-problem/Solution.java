// #24 Trapping Rain Water problem
// Approach: Two pointers with running leftMax / rightMax; process the shorter side, whose
//           water level is fully determined by its own running max.
// Time    : O(n)
// Space   : O(1)
public class Solution {
    static long trap(int[] height) {
        int l = 0, r = height.length - 1;
        int leftMax = 0, rightMax = 0;
        long water = 0;
        while (l < r) {
            if (height[l] < height[r]) {
                // a wall >= height[r] > height[l] exists on the right, so leftMax decides bar l
                leftMax = Math.max(leftMax, height[l]);
                water += leftMax - height[l];
                l++;
            } else {
                rightMax = Math.max(rightMax, height[r]);
                water += rightMax - height[r];
                r--;
            }
        }
        return water;
    }

    public static void main(String[] args) {
        int[][] hs = {{0, 1, 0, 2, 1, 0, 1, 3, 2, 1, 2, 1}, {4, 2, 0, 3, 2, 5}, {3, 2, 1}};
        long[] expected = {6, 9, 0};
        for (int i = 0; i < hs.length; i++)
            System.out.println("expected " + expected[i] + " vs got " + trap(hs[i]));
    }
}
