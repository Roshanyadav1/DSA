// #58 Count and Say problem
// Approach: simulate n-1 rounds of run-length encoding using an i/j block scan.
// Time: O(sum of term lengths) ~ O(1.303^n)   Space: O(|term_n|)
public class Solution {
    static String countAndSay(int n) {
        String cur = "1";
        for (int step = 1; step < n; step++) {
            StringBuilder next = new StringBuilder();
            int i = 0, len = cur.length();
            while (i < len) {
                int j = i;
                while (j < len && cur.charAt(j) == cur.charAt(i)) j++;   // j stops at end of equal block
                next.append(j - i);                                      // count first...
                next.append(cur.charAt(i));                              // ...then the digit
                i = j;
            }
            cur = next.toString();
        }
        return cur;
    }

    public static void main(String[] args) {
        Object[][] tests = {{1, "1"}, {2, "11"}, {3, "21"}, {4, "1211"}, {5, "111221"}, {6, "312211"}};
        for (Object[] t : tests)
            System.out.println("n=" + t[0] + ": expected \"" + t[1] + "\" vs got \""
                + countAndSay((Integer) t[0]) + "\"");
    }
}
