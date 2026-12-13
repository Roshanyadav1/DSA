// #134 Find square root using binary search
// Approach: binary search on the answer r in [0, x] for the largest r with r*r <= x.
// Time: O(log x)   Space: O(1)
public class Solution {
    static int mySqrt(int x) {
        long lo = 0, hi = x, ans = 0;
        while (lo <= hi) {
            long mid = lo + (hi - lo) / 2;
            if (mid * mid <= x) {   // long: mid*mid cannot overflow here
                ans = mid;          // mid works; try to find something bigger
                lo = mid + 1;
            } else {
                hi = mid - 1;       // mid is too large
            }
        }
        return (int) ans;
    }

    public static void main(String[] args) {
        System.out.println("x=8:       expected 2 vs got " + mySqrt(8));
        System.out.println("x=16:      expected 4 vs got " + mySqrt(16));
        System.out.println("x=0:       expected 0 vs got " + mySqrt(0));
        System.out.println("x=INT_MAX: expected 46340 vs got " + mySqrt(Integer.MAX_VALUE));
    }
}
