// #233 Job Sequencing Problem
// Approach: Greedy. Sort jobs by profit (desc) and put each one in the LATEST free slot <= its
//           deadline. A DSU over slots finds that slot fast: find(t) = latest free slot <= t,
//           and after using slot s we link s -> s-1. Slot 0 means "no free slot".
// Time    : O(n log n + n * alpha(D))
// Space   : O(D), D = max deadline (capped at n)
#include <bits/stdc++.h>
using namespace std;

struct SlotDSU {
    vector<int> parent;
    explicit SlotDSU(int d) : parent(d + 1) { iota(parent.begin(), parent.end(), 0); }
    int find(int x) { return parent[x] == x ? x : parent[x] = find(parent[x]); }  // path compression
};

pair<int, int> jobSequencing(const vector<int>& deadline, const vector<int>& profit) {
    int n = (int)deadline.size();
    vector<int> order(n);
    iota(order.begin(), order.end(), 0);
    sort(order.begin(), order.end(), [&](int a, int b) { return profit[a] > profit[b]; });

    int D = 0;
    for (int d : deadline) D = max(D, min(d, n));   // more than n slots is never useful
    SlotDSU dsu(D);

    int count = 0, total = 0;
    for (int i : order) {
        int s = dsu.find(min(deadline[i], n));     // latest free slot on/before deadline
        if (s == 0) continue;                      // no slot left -> skip job
        count++;
        total += profit[i];
        dsu.parent[s] = s - 1;                     // slot s used; next search falls to s-1
    }
    return {count, total};
}

int main() {
    auto r1 = jobSequencing({4, 1, 1, 1}, {20, 10, 40, 30});
    cout << "expected {2, 60}  vs got {" << r1.first << ", " << r1.second << "}\n";
    auto r2 = jobSequencing({2, 1, 2, 1, 1}, {100, 19, 27, 25, 15});
    cout << "expected {2, 127} vs got {" << r2.first << ", " << r2.second << "}\n";
    return 0;
}
