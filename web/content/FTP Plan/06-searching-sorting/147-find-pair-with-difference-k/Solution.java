// #147 Find pair with difference k
// Approach: sort, then two pointers moving in the same direction. Too small a difference ->
//           advance j; too large -> advance i. Guard i != j so k = 0 needs a real duplicate.
// Time: O(n log n)   Space: O(1) extra
import java.util.Arrays;

public class Solution {
    static boolean findPair(int[] input, int k) {
        k = Math.abs(k);
        int[] arr = input.clone();               // sort a copy, not the caller's array
        Arrays.sort(arr);
        int n = arr.length, i = 0, j = 1;
        while (j < n) {
            if (i == j) { j++; continue; }       // never pair an element with itself
            long d = (long) arr[j] - arr[i];
            if (d == k) return true;
            if (d < k) j++;                      // need a bigger difference
            else i++;                            // need a smaller difference
        }
        return false;
    }

    public static void main(String[] args) {
        System.out.println("[5,20,3,2,50,80] k=78: expected true vs got " + findPair(new int[] {5, 20, 3, 2, 50, 80}, 78));
        System.out.println("[90,70,20,80,50] k=45: expected false vs got " + findPair(new int[] {90, 70, 20, 80, 50}, 45));
        System.out.println("[1,2,3] k=0:           expected false vs got " + findPair(new int[] {1, 2, 3}, 0));
        System.out.println("[4,1,4] k=0:           expected true vs got " + findPair(new int[] {4, 1, 4}, 0));
    }
}
