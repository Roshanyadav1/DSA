// #189 Prim's MST algorithm
// Approach: grow one tree from vertex 0, always adding the cheapest edge leaving it (min-heap of
//           (weight, vertex)); skip vertices already in the tree. Correct by the cut property.
// Time: O(E log V)   Space: O(V + E)
#include <bits/stdc++.h>
using namespace std;

int primMST(int V, const vector<vector<pair<int, int>>>& adj) {
    vector<bool> inMST(V, false);
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    pq.push({0, 0});                      // (edge weight to reach it, vertex)
    int total = 0;
    while (!pq.empty()) {
        auto [w, u] = pq.top(); pq.pop();
        if (inMST[u]) continue;           // stale: u was already added more cheaply
        inMST[u] = true;
        total += w;
        for (auto [v, wt] : adj[u])
            if (!inMST[v]) pq.push({wt, v});   // key is the edge weight, not a path length
    }
    return total;
}

int main() {
    int V = 5;
    vector<vector<pair<int, int>>> adj(V);
    vector<array<int, 3>> edges = {{0, 1, 2}, {0, 3, 6}, {1, 2, 3}, {1, 3, 8}, {1, 4, 5}, {2, 4, 7}, {3, 4, 9}};
    for (auto& e : edges) { adj[e[0]].push_back({e[1], e[2]}); adj[e[1]].push_back({e[0], e[2]}); }
    cout << "expected 16 vs got " << primMST(V, adj) << "\n";

    vector<vector<pair<int, int>>> adj2(3);
    for (auto& e : vector<array<int, 3>>{{0, 1, 5}, {1, 2, 3}, {0, 2, 1}}) {
        adj2[e[0]].push_back({e[1], e[2]}); adj2[e[1]].push_back({e[0], e[2]});
    }
    cout << "expected 4 vs got " << primMST(3, adj2) << "\n";
    return 0;
}
