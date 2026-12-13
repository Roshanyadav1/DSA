// Problem : BFS Traversal of a Graph (GFG "BFS of graph") + shortest distances
// Approach: Queue-based breadth-first search; mark vertices visited when they are PUSHED.
// Time    : O(V + E)
// Space   : O(V)
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    // BFS order starting from vertex 0
    vector<int> bfsOfGraph(const vector<vector<int>>& adj) {
        int V = adj.size();
        vector<int> order;
        vector<bool> visited(V, false);
        queue<int> q;
        visited[0] = true;
        q.push(0);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            order.push_back(u);
            for (int v : adj[u]) {
                if (!visited[v]) {
                    visited[v] = true;        // mark now so v is never queued twice
                    q.push(v);
                }
            }
        }
        return order;
    }

    // Shortest distance (in edges) from src to every vertex; -1 if unreachable
    vector<int> shortestDistances(const vector<vector<int>>& adj, int src) {
        vector<int> dist(adj.size(), -1);     // -1 doubles as "not visited"
        queue<int> q;
        dist[src] = 0;
        q.push(src);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (int v : adj[u]) {
                if (dist[v] == -1) {
                    dist[v] = dist[u] + 1;    // first discovery = shortest
                    q.push(v);
                }
            }
        }
        return dist;
    }
};

void print(const string& label, const vector<int>& v) {
    cout << label << "[";
    for (size_t i = 0; i < v.size(); i++) cout << v[i] << (i + 1 < v.size() ? ", " : "");
    cout << "]\n";
}

int main() {
    Solution sol;

    // Example 1: star-ish graph
    vector<vector<int>> adj1 = {{2, 3, 1}, {0}, {0, 4}, {0}, {2}};
    print("Example 1 BFS: ", sol.bfsOfGraph(adj1));                 // [0, 2, 3, 1, 4]

    // Example 2: build adjacency list from an undirected edge list
    int V = 4;
    vector<pair<int, int>> edges = {{0, 1}, {0, 2}, {1, 2}, {1, 3}, {2, 3}};
    vector<vector<int>> adj2(V);
    for (auto [u, v] : edges) {
        adj2[u].push_back(v);
        adj2[v].push_back(u);                 // undirected: add both directions
    }
    print("Example 2 BFS: ", sol.bfsOfGraph(adj2));                 // [0, 1, 2, 3]
    print("Example 2 dist from 0: ", sol.shortestDistances(adj2, 0)); // [0, 1, 1, 2]
    return 0;
}
