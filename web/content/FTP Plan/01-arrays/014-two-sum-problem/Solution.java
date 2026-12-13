// #14 Two Sum problem
// Approach: one pass with a hash map (value -> index); look up the complement before inserting.
// Time: O(n) average   Space: O(n)
import java.util.HashMap;
import java.util.Map;

public class Solution {
    static int[] twoSum(int[] nums, int target) {
        Map<Integer, Integer> seen = new HashMap<>();   // value -> index
        for (int i = 0; i < nums.length; i++) {
            Integer j = seen.get(target - nums[i]);
            if (j != null) return new int[]{j, i};
            seen.put(nums[i], i);             // insert after the lookup so x never pairs with itself
        }
        return new int[]{-1, -1};
    }

    static String str(int[] v) { return "[" + v[0] + "," + v[1] + "]"; }

    public static void main(String[] args) {
        int[][] nums = {{2, 7, 11, 15}, {3, 2, 4}, {3, 3}};
        int[] targets = {9, 6, 6};
        int[][] expected = {{0, 1}, {1, 2}, {0, 1}};
        for (int i = 0; i < nums.length; i++)
            System.out.println("expected " + str(expected[i]) + " vs got " + str(twoSum(nums[i], targets[i])));
    }
}
