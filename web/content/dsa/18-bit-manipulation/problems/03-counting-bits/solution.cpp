/*
 * Problem : Counting Bits (LeetCode 338)
 * Approach: DP on bits. i >> 1 has the same bits as i minus the last one, so
 *           ans[i] = ans[i >> 1] + (i & 1). Also shows ans[i] = ans[i & (i-1)] + 1.
 * Time    : O(n)
 * Space   : O(1) extra (output array is O(n))
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    // ---------- DP using the last bit ----------
    vector<int> countBits(int n) {
        vector<int> ans(n + 1, 0);                // ans[0] = 0
        for (int i = 1; i <= n; i++)
            ans[i] = ans[i >> 1] + (i & 1);       // bits of i without last bit + last bit
        return ans;
    }

    // ---------- DP using the lowest set bit ----------
    vector<int> countBitsLowBit(int n) {
        vector<int> ans(n + 1, 0);
        for (int i = 1; i <= n; i++)
            ans[i] = ans[i & (i - 1)] + 1;        // remove lowest 1 (smaller number) then add it
        return ans;
    }

    // ---------- Brute force: popcount each number ----------
    vector<int> countBitsBrute(int n) {
        vector<int> ans(n + 1);
        for (int i = 0; i <= n; i++) {
            int x = i, c = 0;
            while (x) { x &= x - 1; c++; }        // Kernighan per number
            ans[i] = c;
        }
        return ans;
    }
};

static string show(const vector<int>& v) {
    string s = "[";
    for (size_t i = 0; i < v.size(); i++) s += to_string(v[i]) + (i + 1 < v.size() ? ", " : "");
    return s + "]";
}

int main() {
    Solution s;
    vector<pair<int, vector<int>>> tests = {
        {2, {0, 1, 1}},
        {5, {0, 1, 1, 2, 1, 2}},
        {0, {0}},
    };
    for (auto& [n, expected] : tests) {
        cout << "n = " << n
             << " | dp(i>>1): " << show(s.countBits(n))
             << " | dp(i&(i-1)): " << show(s.countBitsLowBit(n))
             << " | brute: " << show(s.countBitsBrute(n))
             << " | expected: " << show(expected) << "\n";
    }
    return 0;
}
