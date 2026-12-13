// #198 Eulerian path and circuit
// Approach: undirected graph. Check: non-isolated vertices connected, and the number of odd-degree
//           vertices is 0 (circuit -> 2) or 2 (path -> 1), else 0. Build it with Hierholzer's
//           algorithm: walk unused edges with a stack, append vertices on pop, reverse.
// Time: O(V + E)   Space: O(V + E)
#include <bits/stdc++.h>
using namespace std;

struct Euler {
    int V;
    vector<vector<pair<int, int>>> adj;   // (neighbour, edge id)
    int E;

    Euler(int V, const vector<pair<int, int>>& edges) : V(V), adj(V), E(edges.size()) {
        for (int i = 0; i < E; i++) {
            adj[edges[i].first].push_back({edges[i].second, i});
            adj[edges[i].second].push_back({edges[i].first, i});
        }
    }

    // 2 = Eulerian circuit, 1 = Eulerian path, 0 = neither
    int classify() {
        int start = -1;
        for (int u = 0; u < V; u++) if (!adj[u].empty()) { start = u; break; }
        if (start == -1) return 2;                       // no edges
        vector<bool> vis(V, false);                      // connectivity of non-isolated vertices
        stack<int> st;
        st.push(start); vis[start] = true;
        while (!st.empty()) {
            int u = st.top(); st.pop();
            for (auto [v, id] : adj[u]) if (!vis[v]) { vis[v] = true; st.push(v); }
        }
        int odd = 0;
        for (int u = 0; u < V; u++) {
            if (!adj[u].empty() && !vis[u]) return 0;    // edges in two separate components
            if (adj[u].size() % 2) odd++;
        }
        return odd == 0 ? 2 : odd == 2 ? 1 : 0;
    }

    vector<int> hierholzer() {
        int start = 0;
        for (int u = 0; u < V; u++) if (adj[u].size() % 2) { start = u; break; }   // path must start at an odd vertex
        vector<bool> used(E, false);
        vector<size_t> ptr(V, 0);                        // next adjacency index to try per vertex
        vector<int> path;
        stack<int> st;
        st.push(start);
        while (!st.empty()) {
            int u = st.top();
            while (ptr[u] < adj[u].size() && used[adj[u][ptr[u]].second]) ptr[u]++;   // skip used edges
            if (ptr[u] == adj[u].size()) {               // stuck: u is final at this position
                path.push_back(u);
                st.pop();
            } else {
                auto [v, id] = adj[u][ptr[u]];
                used[id] = true;
                st.push(v);
            }
        }
        reverse(path.begin(), path.end());
        return path;
    }
};

string str(const vector<int>& v) {
    string s;
    for (size_t i = 0; i < v.size(); i++) s += (i ? " " : "") + to_string(v[i]);
    return s;
}

int main() {
    Euler g1(3, {{0, 1}, {1, 2}, {2, 0}});
    cout << "expected 2 vs got " << g1.classify() << ", circuit expected 0 1 2 0 vs got " << str(g1.hierholzer()) << "\n";
    Euler g2(4, {{0, 1}, {1, 2}, {2, 0}, {0, 3}});
    cout << "expected 1 vs got " << g2.classify() << ", path expected 0 1 2 0 3 vs got " << str(g2.hierholzer()) << "\n";
    Euler g3(4, {{0, 1}, {0, 2}, {0, 3}});
    cout << "expected 0 vs got " << g3.classify() << "\n";   // star: 4 odd-degree vertices
    return 0;
}
