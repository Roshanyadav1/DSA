// #196 Strongly connected components (Kosaraju's)
// Approach: (1) DFS, push vertices by finish time; (2) transpose the graph; (3) DFS the transpose
//           in decreasing finish time; each DFS tree is one SCC.
// Time: O(V + E)   Space: O(V + E)
#include <bits/stdc++.h>
using namespace std;

void dfs1(int u, const vector<vector<int>>& adj, vector<bool>& vis, stack<int>& st) {
    vis[u] = true;
    for (int v : adj[u]) if (!vis[v]) dfs1(v, adj, vis, st);
    st.push(u);                                 // pushed after all descendants finish
}

void dfs2(int u, const vector<vector<int>>& radj, vector<bool>& vis, vector<int>& comp) {
    vis[u] = true;
    comp.push_back(u);
    for (int v : radj[u]) if (!vis[v]) dfs2(v, radj, vis, comp);
}

vector<vector<int>> kosaraju(int V, const vector<vector<int>>& adj) {
    vector<bool> vis(V, false);
    stack<int> st;
    for (int u = 0; u < V; u++) if (!vis[u]) dfs1(u, adj, vis, st);

    vector<vector<int>> radj(V);                // transpose: reverse every edge
    for (int u = 0; u < V; u++) for (int v : adj[u]) radj[v].push_back(u);

    fill(vis.begin(), vis.end(), false);
    vector<vector<int>> sccs;
    while (!st.empty()) {
        int u = st.top(); st.pop();
        if (vis[u]) continue;
        vector<int> comp;
        dfs2(u, radj, vis, comp);               // can only reach u's own SCC in the transpose
        sort(comp.begin(), comp.end());
        sccs.push_back(comp);
    }
    return sccs;
}

int main() {
    int V = 5;
    vector<vector<int>> adj(V);
    for (auto [u, v] : vector<pair<int, int>>{{1, 0}, {0, 2}, {2, 1}, {0, 3}, {3, 4}}) adj[u].push_back(v);
    auto sccs = kosaraju(V, adj);
    cout << "expected 3 vs got " << sccs.size() << "\n";
    cout << "expected {0,1,2} {3} {4} vs got";
    for (auto& c : sccs) {
        cout << " {";
        for (size_t i = 0; i < c.size(); i++) cout << (i ? "," : "") << c[i];
        cout << "}";
    }
    cout << "\n";
    return 0;
}
