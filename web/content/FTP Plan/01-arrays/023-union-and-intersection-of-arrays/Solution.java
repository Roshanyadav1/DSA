// #23 Union and Intersection of arrays
// Approach: Two-pointer merge over two sorted arrays; skip duplicates by comparing with the last element.
// Time    : O(n + m)
// Space   : O(1) extra (besides output)
import java.util.ArrayList;
import java.util.List;

public class Solution {
    // append x only if it differs from the last value (keeps the result distinct)
    static void push(List<Integer> v, int x) {
        if (v.isEmpty() || v.get(v.size() - 1) != x) v.add(x);
    }

    // returns {union, intersection}
    static List<List<Integer>> unionIntersection(int[] a, int[] b) {
        List<Integer> uni = new ArrayList<>(), inter = new ArrayList<>();
        int i = 0, j = 0;
        while (i < a.length && j < b.length) {
            if (a[i] < b[j]) push(uni, a[i++]);       // a[i] can't appear later in b
            else if (a[i] > b[j]) push(uni, b[j++]);
            else {                                    // common value
                push(uni, a[i]);
                push(inter, a[i]);
                i++;
                j++;
            }
        }
        while (i < a.length) push(uni, a[i++]);
        while (j < b.length) push(uni, b[j++]);
        return List.of(uni, inter);
    }

    static String str(List<Integer> v) {
        StringBuilder s = new StringBuilder("[");
        for (int i = 0; i < v.size(); i++) s.append(v.get(i)).append(i + 1 < v.size() ? "," : "");
        return s.append("]").toString();
    }

    public static void main(String[] args) {
        List<List<Integer>> r = unionIntersection(new int[]{1, 1, 2, 3, 4, 5}, new int[]{2, 3, 3, 5, 6});
        System.out.println("union: expected [1,2,3,4,5,6] vs got " + str(r.get(0)));
        System.out.println("intersection: expected [2,3,5] vs got " + str(r.get(1)));

        List<List<Integer>> r2 = unionIntersection(new int[]{2, 2, 2}, new int[]{});
        System.out.println("union: expected [2] vs got " + str(r2.get(0)));
        System.out.println("intersection: expected [] vs got " + str(r2.get(1)));
    }
}
