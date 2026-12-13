// #144 Counting sort
// Approach: count each value (offset by min to allow negatives), prefix-sum the counts so
//           count[v] = #elements <= v, then place elements right-to-left (stable).
// Time: O(n + k)   Space: O(n + k), k = max - min + 1
import java.util.Arrays;
import java.util.stream.Collectors;

public class Solution {
    static int[] countingSort(int[] arr) {
        if (arr.length == 0) return new int[0];
        int mn = Arrays.stream(arr).min().getAsInt();
        int mx = Arrays.stream(arr).max().getAsInt();
        int[] count = new int[mx - mn + 1];
        for (int x : arr) count[x - mn]++;                         // frequencies
        for (int v = 1; v < count.length; v++) count[v] += count[v - 1];   // #elements <= v
        int[] out = new int[arr.length];
        for (int i = arr.length - 1; i >= 0; i--)                  // right-to-left -> stable
            out[--count[arr[i] - mn]] = arr[i];                    // last slot for this value
        return out;
    }

    static String toStr(int[] v) {
        return Arrays.stream(v).mapToObj(String::valueOf).collect(Collectors.joining(",", "[", "]"));
    }

    public static void main(String[] args) {
        System.out.println("expected [1,2,2,3,3,4,8] vs got " + toStr(countingSort(new int[] {4, 2, 2, 8, 3, 3, 1})));
        System.out.println("expected [-10,-5,-3,-1,0,5,8,10] vs got "
                + toStr(countingSort(new int[] {-5, -10, 0, -3, 8, 5, -1, 10})));
    }
}
