// #236 Gas Station Problem
// Approach: One greedy pass. If the running tank goes negative at i, no start in [start..i]
//           can work, so the next candidate is i+1. The overall total decides feasibility.
// Time    : O(n)
// Space   : O(1)
#include <bits/stdc++.h>
using namespace std;

int canCompleteCircuit(const vector<int>& gas, const vector<int>& cost) {
    long long total = 0, tank = 0;
    int start = 0;
    for (int i = 0; i < (int)gas.size(); i++) {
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

int main() {
    cout << "expected 3  vs got " << canCompleteCircuit({1, 2, 3, 4, 5}, {3, 4, 5, 1, 2}) << "\n";
    cout << "expected -1 vs got " << canCompleteCircuit({2, 3, 4}, {3, 4, 3}) << "\n";
    cout << "expected 4  vs got " << canCompleteCircuit({5, 1, 2, 3, 4}, {4, 4, 1, 5, 1}) << "\n";
    return 0;
}
