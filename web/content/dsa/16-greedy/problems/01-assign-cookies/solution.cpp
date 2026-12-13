/*
 * Problem : Assign Cookies (LeetCode 455)
 * Approach: Greedy. Sort greed factors and cookie sizes; give each least-greedy child
 *           the smallest cookie that satisfies them (two pointers).
 * Time    : O(n log n + m log m)
 * Space   : O(1) extra (ignoring sort stack)
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int findContentChildren(vector<int>& g, vector<int>& s) {
        sort(g.begin(), g.end());                 // least greedy child first
        sort(s.begin(), s.end());                 // smallest cookie first
        int i = 0, j = 0;                         // i = child, j = cookie
        while (i < (int)g.size() && j < (int)s.size()) {
            if (s[j] >= g[i]) i++;                // cookie j satisfies child i -> next child
            j++;                                  // cookie j is used, or too small for anyone left
        }
        return i;                                 // number of content children
    }
};

int main() {
    Solution sol;
    struct Test { vector<int> g, s; int expected; };
    vector<Test> tests = {
        {{1, 2, 3}, {1, 1}, 1},
        {{1, 2}, {1, 2, 3}, 2},
        {{10, 9, 8, 7}, {5, 6, 7, 8}, 2},
        {{1, 2}, {}, 0},
    };
    for (auto& t : tests) {
        cout << "g = [";
        for (size_t i = 0; i < t.g.size(); i++) cout << t.g[i] << (i + 1 < t.g.size() ? ", " : "");
        cout << "], s = [";
        for (size_t i = 0; i < t.s.size(); i++) cout << t.s[i] << (i + 1 < t.s.size() ? ", " : "");
        cout << "] -> " << sol.findContentChildren(t.g, t.s)
             << " (expected " << t.expected << ")\n";
    }
    return 0;
}
