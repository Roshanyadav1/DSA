// #12 Move all zeros to end
// Approach: read/write pointers. Swap each non-zero into the write slot w.
// Time: O(n)   Space: O(1)
public class Solution {
    static void moveZeroes(int[] nums) {
        int w = 0;                            // next slot for a non-zero
        for (int r = 0; r < nums.length; r++) {
            if (nums[r] != 0) {
                int t = nums[w];              // swap nums[w] and nums[r]
                nums[w++] = nums[r];
                nums[r] = t;
            }
        }
    }

    static String str(int[] v) {
        StringBuilder s = new StringBuilder("[");
        for (int i = 0; i < v.length; i++) s.append(v[i]).append(i + 1 < v.length ? "," : "");
        return s.append("]").toString();
    }

    public static void main(String[] args) {
        int[][] nums = {{0, 1, 0, 3, 12}, {0}, {4, 2, 0, 0, -1}};
        int[][] expected = {{1, 3, 12, 0, 0}, {0}, {4, 2, -1, 0, 0}};
        for (int i = 0; i < nums.length; i++) {
            moveZeroes(nums[i]);
            System.out.println("expected " + str(expected[i]) + " vs got " + str(nums[i]));
        }
    }
}
