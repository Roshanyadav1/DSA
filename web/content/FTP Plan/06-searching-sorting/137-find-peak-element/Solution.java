// #137 Find peak element
// Approach: binary search on the slope. If nums[mid] < nums[mid+1] a peak exists to the right,
//           otherwise at mid or to its left. Converge until lo == hi.
// Time: O(log n)   Space: O(1)
public class Solution {
    static int findPeakElement(int[] nums) {
        int lo = 0, hi = nums.length - 1;
        while (lo < hi) {                       // mid < hi, so mid+1 is always in range
            int mid = lo + (hi - lo) / 2;
            if (nums[mid] < nums[mid + 1]) lo = mid + 1;   // uphill: peak is strictly right
            else hi = mid;                                 // downhill: mid may be the peak
        }
        return lo;
    }

    public static void main(String[] args) {
        System.out.println("[1,2,3,1]:       expected 2 vs got " + findPeakElement(new int[] {1, 2, 3, 1}));
        System.out.println("[1,2,1,3,5,6,4]: expected 5 vs got " + findPeakElement(new int[] {1, 2, 1, 3, 5, 6, 4}));
        System.out.println("[7]:             expected 0 vs got " + findPeakElement(new int[] {7}));
    }
}
