// #27 Longest consecutive subsequence
// Approach: Hash set; only walk forward from run starts (values whose predecessor is absent).
// Time    : O(n) average
// Space   : O(n)
import java.util.HashSet;
import java.util.Set;

public class Solution {
    static int longestConsecutive(int[] nums) {
        Set<Integer> st = new HashSet<>();     // dedupes, O(1) membership
        for (int x : nums) st.add(x);
        int best = 0;
        for (int x : st) {
            if (x != Integer.MIN_VALUE && st.contains(x - 1)) continue;  // not a run start, someone else counts it
            int y = x, len = 1;
            while (y != Integer.MAX_VALUE && st.contains(y + 1)) {        // guard y + 1 overflow
                y++;
                len++;
            }
            best = Math.max(best, len);
        }
        return best;
    }

    public static void main(String[] args) {
        int[][] nums = {{100, 4, 200, 1, 3, 2}, {0, 3, 7, 2, 5, 8, 4, 6, 0, 1}, {}, {1, 2, 2, 3}};
        int[] expected = {4, 9, 0, 3};
        for (int i = 0; i < nums.length; i++)
            System.out.println("expected " + expected[i] + " vs got " + longestConsecutive(nums[i]));
    }
}
