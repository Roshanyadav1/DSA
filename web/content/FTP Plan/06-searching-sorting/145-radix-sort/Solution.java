// #145 Radix sort
// Approach: LSD radix sort. For each decimal digit (ones, tens, ...), run a stable counting
//           sort on that digit. Stability preserves the order established by earlier digits.
// Time: O(d * (n + 10))   Space: O(n + 10)   (non-negative integers)
import java.util.Arrays;
import java.util.stream.Collectors;

public class Solution {
    static void countingSortByDigit(int[] a, int exp) {
        int[] out = new int[a.length];
        int[] count = new int[10];
        for (int x : a) count[(x / exp) % 10]++;
        for (int d = 1; d < 10; d++) count[d] += count[d - 1];   // positions end here
        for (int i = a.length - 1; i >= 0; i--) {                // right-to-left keeps it stable
            int d = (a[i] / exp) % 10;
            out[--count[d]] = a[i];
        }
        System.arraycopy(out, 0, a, 0, a.length);                // write back into the input
    }

    static void radixSort(int[] a) {
        if (a.length == 0) return;
        int mx = Arrays.stream(a).max().getAsInt();
        for (long exp = 1; mx / exp > 0; exp *= 10)               // long: exp*10 can't overflow
            countingSortByDigit(a, (int) exp);
    }

    static String toStr(int[] v) {
        return Arrays.stream(v).mapToObj(String::valueOf).collect(Collectors.joining(",", "[", "]"));
    }

    public static void main(String[] args) {
        int[] a = {170, 45, 75, 90, 802, 24, 2, 66};
        radixSort(a);
        System.out.println("expected [2,24,45,66,75,90,170,802] vs got " + toStr(a));

        int[] b = {0, 0, 0};
        radixSort(b);
        System.out.println("expected [0,0,0] vs got " + toStr(b));
    }
}
