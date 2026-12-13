// #47 Find the frequency of characters
// Approach: 256-slot counting array indexed by the character; scan slots in ASCII order.
// Time: O(n)   Space: O(1) (fixed 256 counters)
public class Solution {
    // Returns a formatted "c: count, ..." string, characters in ascending code order.
    static String charFrequency(String s) {
        int[] freq = new int[256];
        for (int i = 0; i < s.length(); i++) freq[s.charAt(i) & 0xFF]++;   // mask keeps index in 0..255
        StringBuilder out = new StringBuilder();
        for (int c = 0; c < 256; c++) {
            if (freq[c] > 0) {
                if (out.length() > 0) out.append(", ");
                out.append(c == ' ' ? "' '" : String.valueOf((char) c)).append(": ").append(freq[c]);
            }
        }
        return out.toString();
    }

    public static void main(String[] args) {
        String[][] tests = {
            {"banana", "a: 3, b: 1, n: 2"},
            {"hello world", "' ': 1, d: 1, e: 1, h: 1, l: 3, o: 2, r: 1, w: 1"}};
        for (String[] t : tests)
            System.out.println("\"" + t[0] + "\":\n  expected " + t[1] + "\n  got      " + charFrequency(t[0]));
    }
}
