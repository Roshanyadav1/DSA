// #236 Gas Station Problem
// Approach: One greedy pass. If the running tank goes negative at i, no start in [start..i]
//           can work, so the next candidate is i+1. The overall total decides feasibility.
// Time    : O(n)
// Space   : O(1)
public class Solution {
    static int canCompleteCircuit(int[] gas, int[] cost) {
        long total = 0, tank = 0;
        int start = 0;
        for (int i = 0; i < gas.length; i++) {
            int diff = gas[i] - cost[i];
            total += diff;
            tank += diff;
            if (tank < 0) {          // can't reach i+1 from 'start' -> try from i+1
                start = i + 1;
                tank = 0;
            }
        }
        return total >= 0 ? start : -1;   // enough fuel overall <=> a valid start exists
    }

    public static void main(String[] args) {
        System.out.println("expected 3  vs got " + canCompleteCircuit(new int[]{1, 2, 3, 4, 5}, new int[]{3, 4, 5, 1, 2}));
        System.out.println("expected -1 vs got " + canCompleteCircuit(new int[]{2, 3, 4}, new int[]{3, 4, 3}));
        System.out.println("expected 4  vs got " + canCompleteCircuit(new int[]{5, 1, 2, 3, 4}, new int[]{4, 4, 1, 5, 1}));
    }
}
