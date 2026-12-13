// #70 Suffix Array / Trie problems
// Approach: suffix array by prefix doubling (sort by rank pairs), LCP by Kasai; then
//           longest repeated substring = max LCP, distinct substrings = n(n+1)/2 - sum(LCP).
// Time: O(n log^2 n) for SA + O(n) for LCP   Space: O(n)
import java.util.Arrays;

public class Solution {
    static int[] buildSuffixArray(String s) {
        int n = s.length();
        Integer[] sa = new Integer[n];            // boxed so we can sort with a comparator
        int[] rnk = new int[n];
        for (int i = 0; i < n; i++) { sa[i] = i; rnk[i] = s.charAt(i); }
        for (int k = 1; ; k <<= 1) {
            final int step = k;
            final int[] r = rnk;
            // key of suffix i = (rank of first k chars, rank of next k chars or -1 if past the end)
            java.util.Comparator<Integer> cmp = (a, b) -> {
                if (r[a] != r[b]) return Integer.compare(r[a], r[b]);
                int ra = a + step < n ? r[a + step] : -1;
                int rb = b + step < n ? r[b + step] : -1;
                return Integer.compare(ra, rb);
            };
            Arrays.sort(sa, cmp);
            int[] tmp = new int[n];
            tmp[sa[0]] = 0;
            for (int i = 1; i < n; i++)                         // equal keys share a rank
                tmp[sa[i]] = tmp[sa[i - 1]] + (cmp.compare(sa[i - 1], sa[i]) < 0 ? 1 : 0);
            rnk = tmp;
            if (rnk[sa[n - 1]] == n - 1) break;                 // all ranks distinct: fully sorted
        }
        int[] out = new int[n];
        for (int i = 0; i < n; i++) out[i] = sa[i];
        return out;
    }

    // Kasai: lcp[p] = LCP(suffix sa[p-1], suffix sa[p]); lcp[0] = 0.
    static int[] buildLcp(String s, int[] sa) {
        int n = s.length();
        int[] pos = new int[n], lcp = new int[n];
        for (int i = 0; i < n; i++) pos[sa[i]] = i;
        int h = 0;
        for (int i = 0; i < n; i++) {                           // text order, not SA order
            if (pos[i] == 0) { h = 0; continue; }
            int j = sa[pos[i] - 1];                             // previous suffix in sorted order
            while (i + h < n && j + h < n && s.charAt(i + h) == s.charAt(j + h)) h++;
            lcp[pos[i]] = h;
            if (h > 0) h--;                                     // next suffix keeps at least h-1
        }
        return lcp;
    }

    public static void main(String[] args) {
        String[] strs = {"banana", "aaaa", "abc"};
        int[][] expSa = {{5, 3, 1, 0, 4, 2}, {3, 2, 1, 0}, {0, 1, 2}};
        int[][] expLcp = {{0, 1, 3, 0, 0, 2}, {0, 1, 2, 3}, {0, 0, 0}};
        String[] expRepeat = {"ana", "aaa", ""};
        long[] expDistinct = {15, 4, 6};
        for (int t = 0; t < strs.length; t++) {
            String s = strs[t];
            int[] sa = buildSuffixArray(s), lcp = buildLcp(s, sa);
            int best = 0, at = 0;
            long n = s.length(), sum = 0;
            for (int i = 0; i < lcp.length; i++) {
                sum += lcp[i];
                if (lcp[i] > best) { best = lcp[i]; at = sa[i]; }
            }
            String repeat = s.substring(at, at + best);
            long distinct = n * (n + 1) / 2 - sum;
            System.out.println("\"" + s + "\"");
            System.out.println("  SA:       expected " + Arrays.toString(expSa[t]) + " vs got " + Arrays.toString(sa));
            System.out.println("  LCP:      expected " + Arrays.toString(expLcp[t]) + " vs got " + Arrays.toString(lcp));
            System.out.println("  repeat:   expected \"" + expRepeat[t] + "\" vs got \"" + repeat + "\"");
            System.out.println("  distinct: expected " + expDistinct[t] + " vs got " + distinct);
        }
    }
}
