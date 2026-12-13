// #1 Find the largest element in an array
// Approach: single pass, keep a running maximum initialised to arr[0].
// Time: O(n)   Space: O(1)
public class Solution {
    static int findLargest(int[] arr) {
        int mx = arr[0];                      // start from a real element, not 0 (handles negatives)
        for (int i = 1; i < arr.length; i++)
            if (arr[i] > mx) mx = arr[i];
        return mx;
    }

    public static void main(String[] args) {
        int[][] arrs = {{3, 7, 2, 9, 4}, {-5, -2, -8}, {42}};
        int[] expected = {9, -2, 42};
        for (int i = 0; i < arrs.length; i++)
            System.out.println("expected " + expected[i] + " vs got " + findLargest(arrs[i]));
    }
}
