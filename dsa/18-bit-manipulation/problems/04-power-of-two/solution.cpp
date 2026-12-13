/*
 * Problem : Power of Two (LeetCode 231)
 * Approach: A power of two has exactly one set bit. n & (n - 1) clears the lowest set bit,
 *           so for n > 0 the result is 0 iff n is a power of two.
 * Time    : O(1)
 * Space   : O(1)
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    // ---------- Optimal: one bit trick ----------
    bool isPowerOfTwo(int n) {
        // n > 0 rejects 0 and negatives (INT_MIN has one set bit!) and,
        // thanks to short-circuit &&, prevents n - 1 overflowing for INT_MIN.
        return n > 0 && (n & (n - 1)) == 0;
    }

    // ---------- Brute force: divide by 2 while even ----------
    bool isPowerOfTwoLoop(int n) {
        if (n <= 0) return false;
        while (n % 2 == 0) n /= 2;                // strip factors of 2
        return n == 1;                            // nothing else may remain
    }

    // ---------- Alternative: lowest set bit equals the number ----------
    bool isPowerOfTwoLowBit(int n) {
        if (n <= 0) return false;
        long long x = n;                          // long long avoids -INT_MIN overflow
        return (x & -x) == x;
    }
};

int main() {
    Solution s;
    vector<pair<int, bool>> tests = {
        {1, true}, {16, true}, {3, false}, {0, false}, {-16, false},
        {INT_MIN, false}, {1 << 30, true}, {INT_MAX, false},
    };
    cout << boolalpha;
    for (auto [n, expected] : tests) {
        cout << "n = " << n
             << " | bit trick: " << s.isPowerOfTwo(n)
             << " | loop: " << s.isPowerOfTwoLoop(n)
             << " | low bit: " << s.isPowerOfTwoLowBit(n)
             << " | expected: " << expected << "\n";
    }
    return 0;
}
