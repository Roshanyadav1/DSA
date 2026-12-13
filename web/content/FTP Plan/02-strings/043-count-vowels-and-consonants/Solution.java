// #43 Count vowels and consonants
// Approach: single pass; skip non-letters, lowercase, then classify as vowel or consonant.
// Time: O(n)   Space: O(1)
public class Solution {
    static int[] countVowelsConsonants(String s) {
        int vowels = 0, consonants = 0;
        for (int i = 0; i < s.length(); i++) {
            char c = s.charAt(i);
            if (!Character.isLetter(c)) continue;      // digits/spaces/punctuation are neither
            char low = Character.toLowerCase(c);
            if (low == 'a' || low == 'e' || low == 'i' || low == 'o' || low == 'u') vowels++;
            else consonants++;
        }
        return new int[] {vowels, consonants};
    }

    public static void main(String[] args) {
        Object[][] tests = {
            {"Hello, World!", 3, 7}, {"C++ 17", 0, 1}, {"Hi, Ai", 3, 1}, {"", 0, 0}};
        for (Object[] t : tests) {
            String s = (String) t[0];
            int[] r = countVowelsConsonants(s);
            System.out.println("\"" + s + "\": expected (" + t[1] + ", " + t[2] + ") vs got ("
                + r[0] + ", " + r[1] + ")");
        }
    }
}
