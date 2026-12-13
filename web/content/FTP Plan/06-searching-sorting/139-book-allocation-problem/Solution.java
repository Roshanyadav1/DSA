// #139 Book allocation problem
// Approach: binary search the page cap in [max(arr), sum(arr)]. For a cap, greedily count how
//           many students are needed (contiguous blocks). Find the smallest cap needing <= k.
// Time: O(n log(sum))   Space: O(1)
import java.util.Arrays;

public class Solution {
    static int studentsNeeded(int[] arr, long cap) {
        int students = 1;
        long pages = 0;
        for (int b : arr) {
            if (pages + b > cap) {   // this book doesn't fit: give it to a new student
                students++;
                pages = b;
            } else {
                pages += b;
            }
        }
        return students;
    }

    static long allocateBooks(int[] arr, int k) {
        if (k > arr.length) return -1;   // someone would get no book
        long lo = Arrays.stream(arr).max().getAsInt();
        long hi = Arrays.stream(arr).asLongStream().sum();
        long ans = hi;
        while (lo <= hi) {
            long mid = lo + (hi - lo) / 2;
            if (studentsNeeded(arr, mid) <= k) {
                ans = mid;        // feasible: try a smaller cap
                hi = mid - 1;
            } else {
                lo = mid + 1;     // cap too small: needs too many students
            }
        }
        return ans;
    }

    public static void main(String[] args) {
        System.out.println("[12,34,67,90] k=2: expected 113 vs got " + allocateBooks(new int[] {12, 34, 67, 90}, 2));
        System.out.println("[15,17,20] k=5:    expected -1 vs got " + allocateBooks(new int[] {15, 17, 20}, 5));
        System.out.println("[15,17,20] k=2:    expected 32 vs got " + allocateBooks(new int[] {15, 17, 20}, 2));
    }
}
