// #53 Group Anagrams
// Approach: canonical key = sorted word; hash map key -> list of words.
// Time: O(n * k log k)   Space: O(n * k)
import java.util.ArrayList;
import java.util.Arrays;
import java.util.Collections;
import java.util.HashMap;
import java.util.List;
import java.util.Map;

public class Solution {
    static List<List<String>> groupAnagrams(String[] strs) {
        Map<String, List<String>> groups = new HashMap<>();
        for (String w : strs) {
            char[] chars = w.toCharArray();
            Arrays.sort(chars);                     // all anagrams share the same sorted form
            String key = new String(chars);
            groups.computeIfAbsent(key, k -> new ArrayList<>()).add(w);   // create group if new
        }
        return new ArrayList<>(groups.values());
    }

    // Sort words inside groups and the groups themselves so output is deterministic.
    static String show(List<List<String>> g) {
        List<String> parts = new ArrayList<>();
        for (List<String> v : g) {
            List<String> copy = new ArrayList<>(v);
            Collections.sort(copy);
            parts.add("[" + String.join(",", copy) + "]");
        }
        Collections.sort(parts);                    // lexicographic on the rendered groups
        return "[" + String.join(", ", parts) + "]";
    }

    public static void main(String[] args) {
        String[] strs = {"eat", "tea", "tan", "ate", "nat", "bat"};
        List<List<String>> expected = Arrays.asList(
            Arrays.asList("eat", "tea", "ate"), Arrays.asList("tan", "nat"), Arrays.asList("bat"));
        System.out.println("expected " + show(expected));
        System.out.println("got      " + show(groupAnagrams(strs)));
    }
}
