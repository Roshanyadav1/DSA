// #19 Sort 0s, 1s, 2s (Dutch National Flag)
// Approach: three pointers. [0,low) = 0s, [low,mid) = 1s, [mid,high] = unknown, (high,n) = 2s.
// Time: O(n), one pass   Space: O(1)
public class Solution {
    static void swap(int[] a, int i, int j) {
        int t = a[i];
        a[i] = a[j];
        a[j] = t;
    }

    static void sortColors(int[] nums) {
        int low = 0, mid = 0, high = nums.length - 1;
        while (mid <= high) {
            if (nums[mid] == 0) swap(nums, low++, mid++);   // the swapped-in value is a known 1 (or itself)
            else if (nums[mid] == 1) mid++;
            else swap(nums, mid, high--);                   // don't move mid: the new value is unchecked
        }
    }

    static String str(int[] v) {
        StringBuilder s = new StringBuilder("[");
        for (int i = 0; i < v.length; i++) s.append(v[i]).append(i + 1 < v.length ? "," : "");
        return s.append("]").toString();
    }

    public static void main(String[] args) {
        int[][] nums = {{2, 0, 2, 1, 1, 0}, {2, 0, 1}, {1}, {2, 2, 0, 0}};
        int[][] expected = {{0, 0, 1, 1, 2, 2}, {0, 1, 2}, {1}, {0, 0, 2, 2}};
        for (int i = 0; i < nums.length; i++) {
            sortColors(nums[i]);
            System.out.println("expected " + str(expected[i]) + " vs got " + str(nums[i]));
        }
    }
}
