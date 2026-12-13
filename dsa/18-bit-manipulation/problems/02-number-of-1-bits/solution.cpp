/*
 * Problem : Number of 1 Bits / Hamming Weight (LeetCode 191)
 * Approach: Brian Kernighan's trick: n & (n - 1) clears the lowest set bit,
 *           so count how many times we can do that before n becomes 0.
 * Time    : O(k), k = number of set bits (<= 32)
 * Space   : O(1)
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    // ---------- Optimal: Kernighan ----------
    int hammingWeight(int n) {
        unsigned int x = n;                       // unsigned: safe bit ops for any input
        int count = 0;
        while (x) {
            x &= x - 1;                           // drop the lowest set bit
            count++;
        }
        return count;
    }

    // ---------- Brute force: check all 32 positions ----------
    int hammingWeightLoop(int n) {
        unsigned int x = n;
        int count = 0;
        for (int i = 0; i < 32; i++)
            if ((x >> i) & 1u) count++;           // is bit i set?
        return count;
    }
};

int main() {
    Solution s;
    vector<pair<int, int>> tests = {{11, 3}, {128, 1}, {2147483645, 30}, {1, 1}, {2147483647, 31}};
    for (auto [n, expected] : tests) {
        cout << "n = " << n << " (" << bitset<32>(n) << ")"
             << " | kernighan: " << s.hammingWeight(n)
             << " | loop: " << s.hammingWeightLoop(n)
             << " | builtin: " << __builtin_popcount((unsigned int)n)
             << " | expected: " << expected << "\n";
    }
    return 0;
}
