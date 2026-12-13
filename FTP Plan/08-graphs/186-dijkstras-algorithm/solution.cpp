// #186 Dijkstra's algorithm
// Approach: min-heap of (distance, node); always finalize the closest node, relax its edges,
//           skip stale heap entries. Requires non-negative weights.
// Time: O((V + E) log V)   Space: O(V + E)
#include <bits/stdc++.h>
using namespace std;

vector<int> dijkstra(int V, const vector<vector<pair<int, int>>>& adj, int src) {
    const int INF = INT_MAX;
    vector<int> dist(V, INF);
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    dist[src] = 0;
    pq.push({0, src});
    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        if (d > dist[u]) continue;              // stale entry: a shorter path was already found
        for (auto [v, w] : adj[u]) {
            if (dist[u] + w < dist[v]) {        // relax edge u -> v
                dist[v] = dist[u] + w;
                pq.push({dist[v], v});
            }
        }
    }
    for (int& x : dist) if (x == INF) x = -1;   // unreachable
    return dist;
}

string str(const vector<int>& v) {
    string s = "[";
    for (size_t i = 0; i < v.size(); i++) s += (i ? "," : "") + to_string(v[i]);
    return s + "]";
}

int main() {
    int V = 5;
    vector<vector<pair<int, int>>> adj(V);
    vector<array<int, 3>> edges = {{0, 1, 4}, {0, 2, 1}, {2, 1, 2}, {1, 3, 1}, {2, 3, 5}, {3, 4, 3}};
    for (auto& e : edges) { adj[e[0]].push_back({e[1], e[2]}); adj[e[1]].push_back({e[0], e[2]}); }
    cout << "expected [0,3,1,4,7] vs got " << str(dijkstra(V, adj, 0)) << "\n";

    vector<vector<pair<int, int>>> adj2(3);
    adj2[0].push_back({1, 5});                  // vertex 2 unreachable
    cout << "expected [0,5,-1] vs got " << str(dijkstra(3, adj2, 0)) << "\n";
    return 0;
}
