// #231 Largest Number formed from Array
// Approach: Greedy custom sort. Put a before b iff a+b > b+a (as strings), then concatenate.
//           If the biggest piece is "0", every number is 0 -> answer "0".
// Time    : O(n log n * k), k = max digits
// Space   : O(n * k)
import java.util.Arrays;

public class Solution {
    static String largestNumber(int[] nums) {
        String[] s = new String[nums.length];
        for (int i = 0; i < nums.length; i++) s[i] = Integer.toString(nums[i]);
        // which concatenation order is bigger? (b+a).compareTo(a+b) < 0 puts a first
        Arrays.sort(s, (a, b) -> (b + a).compareTo(a + b));
        if (s.length == 0 || s[0].equals("0")) return "0";   // all zeros -> avoid "000"
        StringBuilder res = new StringBuilder();
        for (String t : s) res.append(t);
        return res.toString();
    }

    public static void main(String[] args) {
        int[][] tests = {{3, 30, 34, 5, 9}, {10, 2}, {0, 0}, {121, 12}};
        String[] exp = {"9534330", "210", "0", "12121"};
        for (int i = 0; i < tests.length; i++)
            System.out.println("expected " + exp[i] + " vs got " + largestNumber(tests[i]));
    }
}
