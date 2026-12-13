// #179 Detect cycle in directed graph
// Approach: 3-colour DFS (0 = unvisited, 1 = on current path, 2 = done). An edge to a colour-1
//           node is a back edge, i.e. a cycle. Kahn's BFS version included.
// Time: O(V + E)   Space: O(V)
#include <bits/stdc++.h>
using namespace std;

bool dfs(int u, const vector<vector<int>>& adj, vector<int>& color) {
    color[u] = 1;                         // u is on the current path
    for (int v : adj[u]) {
        if (color[v] == 1) return true;   // back edge to an ancestor
        if (color[v] == 0 && dfs(v, adj, color)) return true;
    }
    color[u] = 2;                         // leaving the path
    return false;
}

bool isCyclic(int V, const vector<vector<int>>& adj) {
    vector<int> color(V, 0);
    for (int u = 0; u < V; u++)
        if (color[u] == 0 && dfs(u, adj, color)) return true;
    return false;
}

bool isCyclicKahn(int V, const vector<vector<int>>& adj) {
    vector<int> indeg(V, 0);
    for (int u = 0; u < V; u++) for (int v : adj[u]) indeg[v]++;
    queue<int> q;
    for (int u = 0; u < V; u++) if (indeg[u] == 0) q.push(u);
    int removed = 0;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        removed++;
        for (int v : adj[u]) if (--indeg[v] == 0) q.push(v);
    }
    return removed < V;                   // nodes never freed are stuck on a cycle
}

int main() {
    vector<vector<int>> a1 = {{1}, {2}, {3}, {1}};
    vector<vector<int>> a2 = {{1, 2}, {3}, {3}, {}};
    cout << boolalpha;
    cout << "expected true vs got " << isCyclic(4, a1) << " (kahn " << isCyclicKahn(4, a1) << ")\n";
    cout << "expected false vs got " << isCyclic(4, a2) << " (kahn " << isCyclicKahn(4, a2) << ")\n";
    return 0;
}
