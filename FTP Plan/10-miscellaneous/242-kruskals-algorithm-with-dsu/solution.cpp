// #242 Kruskal's Algorithm with DSU
// Approach: Sort edges by weight; greedily take each edge whose endpoints are in different
//           DSU components (unite succeeds = no cycle). Stop after V-1 edges.
// Time    : O(E log E)
// Space   : O(V + E)
#include <bits/stdc++.h>
using namespace std;

struct DSU {
    vector<int> parent, sz;
    explicit DSU(int n) : parent(n), sz(n, 1) { iota(parent.begin(), parent.end(), 0); }
    int find(int x) { return parent[x] == x ? x : parent[x] = find(parent[x]); }
    bool unite(int a, int b) {
        a = find(a), b = find(b);
        if (a == b) return false;            // same component -> edge would form a cycle
        if (sz[a] < sz[b]) swap(a, b);
        parent[b] = a;
        sz[a] += sz[b];
        return true;
    }
};

struct Edge { int u, v, w; };

// Returns MST weight, or -1 if the graph is disconnected. Fills 'chosen' with MST edges.
long long kruskal(int V, vector<Edge> edges, vector<Edge>& chosen) {
    sort(edges.begin(), edges.end(), [](const Edge& a, const Edge& b) { return a.w < b.w; });
    DSU dsu(V);
    long long total = 0;
    chosen.clear();
    for (const Edge& e : edges) {
        if (dsu.unite(e.u, e.v)) {           // cheapest edge joining two components
            total += e.w;
            chosen.push_back(e);
            if ((int)chosen.size() == V - 1) break;   // tree complete
        }
    }
    return (int)chosen.size() == V - 1 ? total : -1;
}

int main() {
    vector<Edge> chosen;
    long long w = kruskal(4, {{0, 1, 10}, {0, 2, 6}, {0, 3, 5}, {1, 3, 15}, {2, 3, 4}}, chosen);
    cout << "MST weight: expected 19 vs got " << w << "\n";
    cout << "MST edges : expected (2,3,4) (0,3,5) (0,1,10) vs got";
    for (auto& e : chosen) cout << " (" << e.u << "," << e.v << "," << e.w << ")";
    cout << "\n";

    long long w2 = kruskal(4, {{0, 1, 1}, {2, 3, 2}}, chosen);   // two separate components
    cout << "disconnected: expected -1 vs got " << w2 << "\n";
    return 0;
}
