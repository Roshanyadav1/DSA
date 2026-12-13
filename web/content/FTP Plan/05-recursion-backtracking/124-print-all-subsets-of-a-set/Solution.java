// #124 Print all subsets of a set
// Approach: take/skip backtracking (choose -> explore -> un-choose); bitmask enumeration as a check.
// Time: O(n * 2^n)   Space: O(n) recursion + path (excluding output)
import java.util.ArrayList;
import java.util.Comparator;
import java.util.List;

public class Solution {
    static void dfs(int[] nums, int i, List<Integer> path, List<List<Integer>> out) {
        if (i == nums.length) {             // decided for every element
            out.add(new ArrayList<>(path)); // copy of the current subset
            return;
        }
        path.add(nums[i]);                  // take nums[i]
        dfs(nums, i + 1, path, out);
        path.remove(path.size() - 1);       // undo
        dfs(nums, i + 1, path, out);        // skip nums[i]
    }

    static List<List<Integer>> subsetsBitmask(int[] nums) {
        int n = nums.length;
        List<List<Integer>> out = new ArrayList<>();
        for (int mask = 0; mask < (1 << n); mask++) {
            List<Integer> s = new ArrayList<>();
            for (int j = 0; j < n; j++)
                if ((mask >> j & 1) == 1) s.add(nums[j]);   // bit j set => include nums[j]
            out.add(s);
        }
        return out;
    }

    static String show(List<List<Integer>> v) {
        StringBuilder r = new StringBuilder();
        for (List<Integer> s : v) {
            r.append('[');
            for (int j = 0; j < s.size(); j++) r.append(j > 0 ? "," : "").append(s.get(j));
            r.append("] ");
        }
        return r.toString();
    }

    // lexicographic order on lists, like std::vector's operator<
    static int cmp(List<Integer> x, List<Integer> y) {
        int m = Math.min(x.size(), y.size());
        for (int i = 0; i < m; i++) {
            int c = Integer.compare(x.get(i), y.get(i));
            if (c != 0) return c;
        }
        return Integer.compare(x.size(), y.size());
    }

    public static void main(String[] args) {
        int[] nums = {1, 2, 3};
        List<List<Integer>> out = new ArrayList<>();
        dfs(nums, 0, new ArrayList<>(), out);
        System.out.println("expected [1,2,3] [1,2] [1,3] [1] [2,3] [2] [3] []");
        System.out.println("got      " + show(out));

        List<List<Integer>> bm = subsetsBitmask(nums);
        List<List<Integer>> a = new ArrayList<>(out);
        Comparator<List<Integer>> c = Solution::cmp;
        bm.sort(c);
        a.sort(c);
        System.out.println("bitmask gives same set: expected 1 vs got " + (bm.equals(a) ? 1 : 0));
    }
}
