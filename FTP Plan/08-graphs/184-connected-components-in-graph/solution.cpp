// #184 Connected components in graph
// Approach: count how many times a fresh DFS has to be started; Union-Find version included.
// Time: O(V + E)   Space: O(V + E)
#include <bits/stdc++.h>
using namespace std;

void dfs(int u, const vector<vector<int>>& adj, vector<bool>& vis) {
    vis[u] = true;
    for (int v : adj[u]) if (!vis[v]) dfs(v, adj, vis);
}

int countComponents(int n, const vector<pair<int, int>>& edges) {
    vector<vector<int>> adj(n);
    for (auto [u, v] : edges) { adj[u].push_back(v); adj[v].push_back(u); }
    vector<bool> vis(n, false);
    int count = 0;
    for (int s = 0; s < n; s++)
        if (!vis[s]) { count++; dfs(s, adj, vis); }   // new component found
    return count;
}

struct DSU {
    vector<int> p, sz;
    int comps;
    DSU(int n) : p(n), sz(n, 1), comps(n) { iota(p.begin(), p.end(), 0); }
    int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }   // path compression
    void unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return;
        if (sz[a] < sz[b]) swap(a, b);     // union by size
        p[b] = a; sz[a] += sz[b];
        comps--;                           // two components became one
    }
};

int countComponentsDSU(int n, const vector<pair<int, int>>& edges) {
    DSU d(n);
    for (auto [u, v] : edges) d.unite(u, v);
    return d.comps;
}

int main() {
    vector<pair<int, int>> e1 = {{0, 1}, {1, 2}, {3, 4}};
    cout << "expected 2 vs got " << countComponents(5, e1) << " (dsu " << countComponentsDSU(5, e1) << ")\n";
    cout << "expected 4 vs got " << countComponents(4, {}) << " (dsu " << countComponentsDSU(4, {}) << ")\n";
    return 0;
}
