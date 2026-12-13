// #197 Articulation points & Bridges
// Approach: Tarjan's single DFS with discovery time tin[] and low-link low[].
//           Tree edge u->v is a bridge if low[v] > tin[u]; u is an articulation point if
//           low[v] >= tin[u] (non-root) or u is the root with 2+ DFS children.
// Time: O(V + E)   Space: O(V)
#include <bits/stdc++.h>
using namespace std;

struct Tarjan {
    vector<vector<pair<int, int>>> adj;   // (neighbour, edge id)
    vector<int> tin, low;
    vector<bool> isAP;
    vector<pair<int, int>> bridges;
    int timer = 0;

    Tarjan(int V, const vector<pair<int, int>>& edges) : adj(V), tin(V, -1), low(V, 0), isAP(V, false) {
        for (int i = 0; i < (int)edges.size(); i++) {
            adj[edges[i].first].push_back({edges[i].second, i});
            adj[edges[i].second].push_back({edges[i].first, i});
        }
        for (int u = 0; u < V; u++) if (tin[u] == -1) dfs(u, -1);
    }

    void dfs(int u, int parentEdge) {
        tin[u] = low[u] = timer++;
        int children = 0;
        for (auto [v, id] : adj[u]) {
            if (id == parentEdge) continue;            // skip only the edge we came in on
            if (tin[v] != -1) {
                low[u] = min(low[u], tin[v]);          // back edge
            } else {
                dfs(v, id);
                children++;
                low[u] = min(low[u], low[v]);
                if (low[v] > tin[u]) bridges.push_back({min(u, v), max(u, v)});
                if (parentEdge != -1 && low[v] >= tin[u]) isAP[u] = true;
            }
        }
        if (parentEdge == -1 && children > 1) isAP[u] = true;   // root rule
    }
};

int main() {
    vector<pair<int, int>> edges = {{0, 1}, {1, 2}, {2, 0}, {1, 3}, {3, 4}};
    Tarjan t(5, edges);
    cout << "articulation points expected [1,3] vs got [";
    bool first = true;
    for (int u = 0; u < 5; u++) if (t.isAP[u]) { cout << (first ? "" : ",") << u; first = false; }
    cout << "]\n";
    sort(t.bridges.begin(), t.bridges.end());
    cout << "bridges expected [1-3,3-4] vs got [";
    for (size_t i = 0; i < t.bridges.size(); i++)
        cout << (i ? "," : "") << t.bridges[i].first << "-" << t.bridges[i].second;
    cout << "]\n";
    return 0;
}
