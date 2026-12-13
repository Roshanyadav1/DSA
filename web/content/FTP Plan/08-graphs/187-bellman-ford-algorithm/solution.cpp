// #187 Bellman-Ford algorithm
// Approach: relax every edge V-1 times (a simple shortest path has at most V-1 edges); if a V-th
//           pass still relaxes an edge, there is a reachable negative cycle.
// Time: O(V * E)   Space: O(V)
#include <bits/stdc++.h>
using namespace std;

vector<int> bellmanFord(int V, const vector<array<int, 3>>& edges, int src) {
    const int INF = 1e8;
    vector<int> dist(V, INF);
    dist[src] = 0;
    for (int round = 0; round < V - 1; round++) {
        bool changed = false;
        for (auto& e : edges) {
            int u = e[0], v = e[1], w = e[2];
            if (dist[u] != INF && dist[u] + w < dist[v]) {   // never relax from an unreachable node
                dist[v] = dist[u] + w;
                changed = true;
            }
        }
        if (!changed) break;                                 // already optimal
    }
    for (auto& e : edges)                                    // V-th pass: detect negative cycle
        if (dist[e[0]] != INF && dist[e[0]] + e[2] < dist[e[1]]) return {-1};
    return dist;
}

string str(const vector<int>& v) {
    string s = "[";
    for (size_t i = 0; i < v.size(); i++) s += (i ? "," : "") + to_string(v[i]);
    return s + "]";
}

int main() {
    vector<array<int, 3>> e1 = {{0, 1, -1}, {0, 2, 4}, {1, 2, 3}, {1, 3, 2},
                                {1, 4, 2}, {3, 2, 5}, {3, 1, 1}, {4, 3, -3}};
    cout << "expected [0,-1,2,-2,1] vs got " << str(bellmanFord(5, e1, 0)) << "\n";

    vector<array<int, 3>> e2 = {{0, 1, 1}, {1, 2, -1}, {2, 1, -1}};
    cout << "expected [-1] vs got " << str(bellmanFord(3, e2, 0)) << "\n";
    return 0;
}
