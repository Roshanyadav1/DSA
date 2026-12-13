/*
 * Problem : Gas Station (LeetCode 134)
 * Approach: Greedy single pass. total = sum(gas - cost) decides feasibility;
 *           tank tracks fuel from the current candidate start. When tank < 0 at i,
 *           no start in [start..i] works, so the next candidate is i + 1.
 * Time    : O(n)
 * Space   : O(1)
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int canCompleteCircuit(vector<int>& gas, vector<int>& cost) {
        int total = 0;                            // net fuel over the whole loop
        int tank = 0;                             // fuel since the current candidate start
        int start = 0;
        for (int i = 0; i < (int)gas.size(); i++) {
            int gain = gas[i] - cost[i];          // net change leaving station i
            total += gain;
            tank += gain;
            if (tank < 0) {                       // can't reach i+1 from 'start'
                start = i + 1;                    // and no station in between works either
                tank = 0;                         // restart with an empty tank
            }
        }
        return total >= 0 ? start : -1;           // overall deficit means impossible
    }
};

int main() {
    Solution s;
    struct Test { vector<int> gas, cost; int expected; };
    vector<Test> tests = {
        {{1, 2, 3, 4, 5}, {3, 4, 5, 1, 2}, 3},
        {{2, 3, 4}, {3, 4, 3}, -1},
        {{5}, {4}, 0},
        {{5, 1, 2, 3, 4}, {4, 4, 1, 5, 1}, 4},
    };
    for (auto& t : tests) {
        cout << "gas = [";
        for (size_t i = 0; i < t.gas.size(); i++) cout << t.gas[i] << (i + 1 < t.gas.size() ? ", " : "");
        cout << "], cost = [";
        for (size_t i = 0; i < t.cost.size(); i++) cout << t.cost[i] << (i + 1 < t.cost.size() ? ", " : "");
        cout << "] -> " << s.canCompleteCircuit(t.gas, t.cost)
             << " (expected " << t.expected << ")\n";
    }
    return 0;
}
