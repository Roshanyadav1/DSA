// #178 Detect cycle in undirected graph
// Approach: DFS remembering the parent; a visited neighbour that is not the parent closes a cycle.
//           Union-Find version included as an alternative.
// Time: O(V + E)   Space: O(V)
#include <bits/stdc++.h>
using namespace std;

bool dfs(int u, int parent, const vector<vector<int>>& adj, vector<bool>& visited) {
    visited[u] = true;
    for (int v : adj[u]) {
        if (!visited[v]) {
            if (dfs(v, u, adj, visited)) return true;
        } else if (v != parent) {
            return true;              // reached an already visited node by a different edge
        }
    }
    return false;
}

bool isCycle(int V, const vector<vector<int>>& adj) {
    vector<bool> visited(V, false);
    for (int s = 0; s < V; s++)       // graph may be disconnected
        if (!visited[s] && dfs(s, -1, adj, visited)) return true;
    return false;
}

// Union-Find on the edge list
int findRoot(vector<int>& p, int x) { return p[x] == x ? x : p[x] = findRoot(p, p[x]); }
bool isCycleDSU(int V, const vector<pair<int, int>>& edges) {
    vector<int> p(V);
    iota(p.begin(), p.end(), 0);
    for (auto [u, v] : edges) {
        int a = findRoot(p, u), b = findRoot(p, v);
        if (a == b) return true;      // already connected: this edge closes a cycle
        p[a] = b;
    }
    return false;
}

vector<vector<int>> build(int V, const vector<pair<int, int>>& edges) {
    vector<vector<int>> adj(V);
    for (auto [u, v] : edges) { adj[u].push_back(v); adj[v].push_back(u); }
    return adj;
}

int main() {
    vector<pair<int, int>> e1 = {{0, 1}, {1, 2}, {2, 3}, {3, 1}, {3, 4}};
    vector<pair<int, int>> e2 = {{0, 1}, {1, 2}, {2, 3}};
    cout << boolalpha;
    cout << "expected true vs got " << isCycle(5, build(5, e1)) << " (dsu " << isCycleDSU(5, e1) << ")\n";
    cout << "expected false vs got " << isCycle(4, build(4, e2)) << " (dsu " << isCycleDSU(4, e2) << ")\n";
    return 0;
}
