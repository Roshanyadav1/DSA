// #190 Kruskal's MST algorithm
// Approach: sort edges by weight; take an edge iff it joins two different DSU components.
// Time: O(E log E)   Space: O(V)
#include <bits/stdc++.h>
using namespace std;

struct DSU {
    vector<int> p, rnk;
    DSU(int n) : p(n), rnk(n, 0) { iota(p.begin(), p.end(), 0); }
    int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }   // path compression
    bool unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return false;                 // same component: edge would form a cycle
        if (rnk[a] < rnk[b]) swap(a, b);          // union by rank
        p[b] = a;
        if (rnk[a] == rnk[b]) rnk[a]++;
        return true;
    }
};

int kruskalMST(int V, vector<array<int, 3>> edges) {   // edges as {u, v, w}
    sort(edges.begin(), edges.end(), [](const array<int, 3>& a, const array<int, 3>& b) { return a[2] < b[2]; });
    DSU dsu(V);
    int total = 0, used = 0;
    for (auto& e : edges) {
        if (dsu.unite(e[0], e[1])) {
            total += e[2];
            if (++used == V - 1) break;           // spanning tree complete
        }
    }
    return total;
}

int main() {
    vector<array<int, 3>> e1 = {{0, 1, 2}, {0, 3, 6}, {1, 2, 3}, {1, 3, 8}, {1, 4, 5}, {2, 4, 7}, {3, 4, 9}};
    cout << "expected 16 vs got " << kruskalMST(5, e1) << "\n";
    vector<array<int, 3>> e2 = {{0, 1, 5}, {1, 2, 3}, {0, 2, 1}};
    cout << "expected 4 vs got " << kruskalMST(3, e2) << "\n";
    return 0;
}
