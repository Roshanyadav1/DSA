// #49 Longest common prefix
// Approach: vertical scan; compare column i of every string against strs[0][i].
// Time: O(S) where S = total characters   Space: O(1) extra
public class Solution {
    static String longestCommonPrefix(String[] strs) {
        String first = strs[0];
        for (int i = 0; i < first.length(); i++) {
            char c = first.charAt(i);
            for (int k = 1; k < strs.length; k++)
                // string k ended OR differs in this column -> prefix is first[0..i-1]
                if (i == strs[k].length() || strs[k].charAt(i) != c) return first.substring(0, i);
        }
        return first;
    }

    public static void main(String[] args) {
        String[][] inputs = {{"flower", "flow", "flight"}, {"dog", "racecar", "car"}, {"ab", "a"}, {"alone"}};
        String[] expected = {"fl", "", "a", "alone"};
        for (int i = 0; i < inputs.length; i++)
            System.out.println("expected \"" + expected[i] + "\" vs got \"" + longestCommonPrefix(inputs[i]) + "\"");
    }
}
