// #233 Job Sequencing Problem
// Approach: Greedy. Sort jobs by profit (desc) and put each one in the LATEST free slot <= its
//           deadline. A DSU over slots finds that slot fast: find(t) = latest free slot <= t,
//           and after using slot s we link s -> s-1. Slot 0 means "no free slot".
// Time    : O(n log n + n * alpha(D))
// Space   : O(D), D = max deadline (capped at n)
import java.util.Arrays;

public class Solution {
    static class SlotDSU {
        final int[] parent;

        SlotDSU(int d) {
            parent = new int[d + 1];
            for (int i = 0; i <= d; i++) parent[i] = i;
        }

        int find(int x) {   // path compression
            return parent[x] == x ? x : (parent[x] = find(parent[x]));
        }
    }

    static int[] jobSequencing(int[] deadline, int[] profit) {
        int n = deadline.length;
        Integer[] order = new Integer[n];
        for (int i = 0; i < n; i++) order[i] = i;
        Arrays.sort(order, (a, b) -> Integer.compare(profit[b], profit[a]));   // profit desc

        int D = 0;
        for (int d : deadline) D = Math.max(D, Math.min(d, n));   // more than n slots is never useful
        SlotDSU dsu = new SlotDSU(D);

        int count = 0, total = 0;
        for (int i : order) {
            int s = dsu.find(Math.min(deadline[i], n));   // latest free slot on/before deadline
            if (s == 0) continue;                         // no slot left -> skip job
            count++;
            total += profit[i];
            dsu.parent[s] = s - 1;                        // slot s used; next search falls to s-1
        }
        return new int[]{count, total};
    }

    public static void main(String[] args) {
        int[] r1 = jobSequencing(new int[]{4, 1, 1, 1}, new int[]{20, 10, 40, 30});
        System.out.println("expected {2, 60}  vs got {" + r1[0] + ", " + r1[1] + "}");
        int[] r2 = jobSequencing(new int[]{2, 1, 2, 1, 1}, new int[]{100, 19, 27, 25, 15});
        System.out.println("expected {2, 127} vs got {" + r2[0] + ", " + r2[1] + "}");
    }
}
