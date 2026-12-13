// #2 Find the smallest element in an array
// Approach: single pass, keep a running minimum initialised to arr[0].
// Time: O(n)   Space: O(1)
public class Solution {
    static int findSmallest(int[] arr) {
        int mn = arr[0];                      // start from a real element, not 0 (handles all-positive)
        for (int i = 1; i < arr.length; i++)
            if (arr[i] < mn) mn = arr[i];
        return mn;
    }

    public static void main(String[] args) {
        int[][] arrs = {{12, 4, 19, 1, 8}, {7, 7, 7}, {-3, 5, -10, 2}};
        int[] expected = {1, 7, -10};
        for (int i = 0; i < arrs.length; i++)
            System.out.println("expected " + expected[i] + " vs got " + findSmallest(arrs[i]));
    }
}
