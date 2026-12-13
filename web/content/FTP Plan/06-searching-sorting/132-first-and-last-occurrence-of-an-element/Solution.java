// #132 First and last occurrence of an element
// Approach: two boundary binary searches. On a match, record the index and keep searching
//           left (first occurrence) or right (last occurrence).
// Time: O(log n)   Space: O(1)
public class Solution {
    static int findBound(int[] nums, int target, boolean isFirst) {
        int lo = 0, hi = nums.length - 1, ans = -1;
        while (lo <= hi) {
            int mid = lo + (hi - lo) / 2;
            if (nums[mid] == target) {
                ans = mid;                     // candidate; a better one may exist
                if (isFirst) hi = mid - 1;     // keep looking left
                else lo = mid + 1;             // keep looking right
            } else if (nums[mid] < target) {
                lo = mid + 1;
            } else {
                hi = mid - 1;
            }
        }
        return ans;
    }

    static int[] searchRange(int[] nums, int target) {
        return new int[] {findBound(nums, target, true), findBound(nums, target, false)};
    }

    static String show(int[] v) {
        return "[" + v[0] + "," + v[1] + "]";
    }

    public static void main(String[] args) {
        int[] nums = {5, 7, 7, 8, 8, 10};
        System.out.println("target 8: expected [3,4] vs got " + show(searchRange(nums, 8)));
        System.out.println("target 6: expected [-1,-1] vs got " + show(searchRange(nums, 6)));
        System.out.println("all same: expected [0,3] vs got " + show(searchRange(new int[] {2, 2, 2, 2}, 2)));
    }
}
