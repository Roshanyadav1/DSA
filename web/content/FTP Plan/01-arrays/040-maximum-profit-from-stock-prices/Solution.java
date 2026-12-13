// #40 Maximum profit from stock prices
// Approach: sweep once keeping the cheapest price so far; profit if sold today = price - minSoFar.
// Time: O(n)   Space: O(1)
public class Solution {
    static int maxProfit(int[] prices) {
        if (prices.length == 0) return 0;
        int minSoFar = prices[0], best = 0;                  // best starts at 0: not trading is allowed
        for (int i = 1; i < prices.length; i++) {
            best = Math.max(best, prices[i] - minSoFar);     // sell today
            minSoFar = Math.min(minSoFar, prices[i]);        // today may be the best future buy day
        }
        return best;
    }

    public static void main(String[] args) {
        int[][] prices = {{7, 1, 5, 3, 6, 4}, {7, 6, 4, 3, 1}, {2, 4, 1}};
        int[] expected = {5, 0, 2};
        for (int i = 0; i < prices.length; i++)
            System.out.println("expected " + expected[i] + " vs got " + maxProfit(prices[i]));
    }
}
