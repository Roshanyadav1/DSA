// #7 Check if array is sorted
// Approach: compare each adjacent pair; the first descent means "not sorted".
// Time: O(n)   Space: O(1)
public class Solution {
    static boolean isSorted(int[] arr) {
        for (int i = 1; i < arr.length; i++)  // starts at 1 so arr[i-1] is valid
            if (arr[i] < arr[i - 1]) return false;
        return true;                          // empty / single element counts as sorted
    }

    public static void main(String[] args) {
        int[][] arrs = {{1, 2, 2, 5, 8}, {1, 3, 2, 4}, {5}, {}};
        boolean[] expected = {true, false, true, true};
        for (int i = 0; i < arrs.length; i++)
            System.out.println("expected " + expected[i] + " vs got " + isSorted(arrs[i]));
    }
}
