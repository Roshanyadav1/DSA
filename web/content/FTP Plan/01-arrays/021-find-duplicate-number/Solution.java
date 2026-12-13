// #21 Find duplicate number (fast-slow pointer)
// Approach: Treat i -> nums[i] as a linked list. The duplicate value is the entrance of the
//           cycle; find it with Floyd's tortoise and hare.
// Time    : O(n)
// Space   : O(1)
public class Solution {
    static int findDuplicate(int[] nums) {
        int slow = nums[0], fast = nums[nums[0]];
        while (slow != fast) {          // phase 1: meet somewhere inside the cycle
            slow = nums[slow];
            fast = nums[nums[fast]];
        }
        slow = 0;                       // phase 2: start-to-entrance == meet-to-entrance (mod cycle)
        while (slow != fast) {
            slow = nums[slow];
            fast = nums[fast];
        }
        return slow;                    // cycle entrance = duplicated value
    }

    public static void main(String[] args) {
        int[][] nums = {{1, 3, 4, 2, 2}, {3, 1, 3, 4, 2}, {2, 2, 2, 2, 2}, {1, 1}};
        int[] expected = {2, 3, 2, 1};
        for (int i = 0; i < nums.length; i++)
            System.out.println("expected " + expected[i] + " vs got " + findDuplicate(nums[i]));
    }
}
