// #13 Find majority element (n/2 times)
// Approach: Boyer-Moore voting picks a candidate, then a second pass verifies it.
// Time: O(n)   Space: O(1)
public class Solution {
    static int majorityElement(int[] nums) {
        int candidate = 0, count = 0;
        for (int x : nums) {
            if (count == 0) candidate = x;    // previous votes all cancelled, start fresh
            count += (x == candidate) ? 1 : -1;
        }
        // verify: the candidate is only a majority if it really appears > n/2 times
        int freq = 0;
        for (int x : nums) if (x == candidate) freq++;
        return freq > nums.length / 2 ? candidate : -1;
    }

    public static void main(String[] args) {
        int[][] nums = {{2, 2, 1, 1, 1, 2, 2}, {3, 2, 3}, {1, 2, 3}, {7}};
        int[] expected = {2, 3, -1, 7};
        for (int i = 0; i < nums.length; i++)
            System.out.println("expected " + expected[i] + " vs got " + majorityElement(nums[i]));
    }
}
