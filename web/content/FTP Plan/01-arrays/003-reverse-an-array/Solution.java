// #3 Reverse an array
// Approach: two pointers from both ends, swap and move inward until they meet.
// Time: O(n)   Space: O(1)
public class Solution {
    static void reverseArray(int[] arr) {
        int l = 0, r = arr.length - 1;        // empty array gives r = -1 safely
        while (l < r) {
            int t = arr[l];                   // swap arr[l] and arr[r]
            arr[l++] = arr[r];
            arr[r--] = t;
        }
    }

    static String show(int[] v) {
        StringBuilder s = new StringBuilder("[");
        for (int i = 0; i < v.length; i++) s.append(v[i]).append(i + 1 < v.length ? ", " : "");
        return s.append("]").toString();
    }

    public static void main(String[] args) {
        int[][] arrs = {{1, 2, 3, 4, 5}, {10, 20, 30, 40}, {7}};
        int[][] expected = {{5, 4, 3, 2, 1}, {40, 30, 20, 10}, {7}};
        for (int i = 0; i < arrs.length; i++) {
            reverseArray(arrs[i]);
            System.out.println("expected " + show(expected[i]) + " vs got " + show(arrs[i]));
        }
    }
}
