// #180 Topological sorting
// Approach: Kahn's algorithm (repeatedly take in-degree-0 nodes); DFS post-order version included.
// Time: O(V + E)   Space: O(V)
#include <bits/stdc++.h>
using namespace std;

vector<int> topoSortKahn(int V, const vector<vector<int>>& adj) {
    vector<int> indeg(V, 0), order;
    for (int u = 0; u < V; u++) for (int v : adj[u]) indeg[v]++;
    queue<int> q;
    for (int u = 0; u < V; u++) if (indeg[u] == 0) q.push(u);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        order.push_back(u);
        for (int v : adj[u])
            if (--indeg[v] == 0) q.push(v);   // all prerequisites of v are done
    }
    return order;                             // size < V means there was a cycle
}

void dfs(int u, const vector<vector<int>>& adj, vector<bool>& vis, vector<int>& post) {
    vis[u] = true;
    for (int v : adj[u]) if (!vis[v]) dfs(v, adj, vis, post);
    post.push_back(u);                        // u finishes after all its descendants
}

vector<int> topoSortDFS(int V, const vector<vector<int>>& adj) {
    vector<bool> vis(V, false);
    vector<int> post;
    for (int u = 0; u < V; u++) if (!vis[u]) dfs(u, adj, vis, post);
    reverse(post.begin(), post.end());
    return post;
}

bool isValid(int V, const vector<vector<int>>& adj, const vector<int>& order) {
    if ((int)order.size() != V) return false;
    vector<int> pos(V);
    for (int i = 0; i < V; i++) pos[order[i]] = i;
    for (int u = 0; u < V; u++) for (int v : adj[u]) if (pos[u] > pos[v]) return false;
    return true;
}

string str(const vector<int>& v) {
    string s = "[";
    for (size_t i = 0; i < v.size(); i++) s += (i ? "," : "") + to_string(v[i]);
    return s + "]";
}

int main() {
    int V = 6;
    vector<vector<int>> adj(V);
    vector<pair<int, int>> edges = {{5, 2}, {5, 0}, {4, 0}, {4, 1}, {2, 3}, {3, 1}};
    for (auto [u, v] : edges) adj[u].push_back(v);

    auto k = topoSortKahn(V, adj);
    auto d = topoSortDFS(V, adj);
    cout << "kahn expected [4,5,2,0,3,1] vs got " << str(k) << "\n";
    cout << boolalpha << "dfs order " << str(d) << " valid: expected true vs got " << isValid(V, adj, d) << "\n";
    return 0;
}
