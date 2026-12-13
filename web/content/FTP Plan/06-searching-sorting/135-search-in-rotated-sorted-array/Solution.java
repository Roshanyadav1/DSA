// #135 Search in rotated sorted array
// Approach: one-pass modified binary search. One half around mid is always sorted; check if
//           the target lies inside that sorted half's range and discard the other half.
// Time: O(log n)   Space: O(1)
public class Solution {
    static int searchRotated(int[] nums, int target) {
        int lo = 0, hi = nums.length - 1;
        while (lo <= hi) {
            int mid = lo + (hi - lo) / 2;
            if (nums[mid] == target) return mid;
            if (nums[lo] <= nums[mid]) {                        // left half [lo..mid] is sorted
                if (nums[lo] <= target && target < nums[mid]) hi = mid - 1;
                else lo = mid + 1;
            } else {                                            // right half [mid..hi] is sorted
                if (nums[mid] < target && target <= nums[hi]) lo = mid + 1;
                else hi = mid - 1;
            }
        }
        return -1;
    }

    public static void main(String[] args) {
        int[] nums = {4, 5, 6, 7, 0, 1, 2};
        System.out.println("target 0: expected 4 vs got " + searchRotated(nums, 0));
        System.out.println("target 3: expected -1 vs got " + searchRotated(nums, 3));
        System.out.println("[3,1] t=1: expected 1 vs got " + searchRotated(new int[] {3, 1}, 1));
    }
}
