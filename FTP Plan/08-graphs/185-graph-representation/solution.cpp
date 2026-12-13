// #185 Graph representation (adj list, matrix)
// Approach: build an adjacency matrix (O(V^2) memory, O(1) edge check) and an adjacency list
//           (O(V+E) memory, fast neighbour iteration) from the same undirected edge list.
// Time: O(V^2 + E) matrix, O(V + E) list   Space: same
#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> buildMatrix(int V, const vector<pair<int, int>>& edges) {
    vector<vector<int>> mat(V, vector<int>(V, 0));
    for (auto [u, v] : edges) mat[u][v] = mat[v][u] = 1;   // undirected: both directions
    return mat;
}

vector<vector<int>> buildList(int V, const vector<pair<int, int>>& edges) {
    vector<vector<int>> adj(V);
    for (auto [u, v] : edges) { adj[u].push_back(v); adj[v].push_back(u); }
    return adj;
}

string rowStr(const vector<int>& r) {
    string s;
    for (size_t i = 0; i < r.size(); i++) s += (i ? " " : "") + to_string(r[i]);
    return s;
}

int main() {
    int V = 4;
    vector<pair<int, int>> edges = {{0, 1}, {0, 2}, {1, 2}, {2, 3}};
    auto adj = buildList(V, edges);
    auto mat = buildMatrix(V, edges);

    vector<string> expList = {"1 2", "0 2", "0 1 3", "2"};
    vector<string> expMat = {"0 1 1 0", "1 0 1 0", "1 1 0 1", "0 0 1 0"};
    cout << "Adjacency list:\n";
    for (int u = 0; u < V; u++)
        cout << "  " << u << ": expected " << expList[u] << " vs got " << rowStr(adj[u]) << "\n";
    cout << "Adjacency matrix:\n";
    for (int u = 0; u < V; u++)
        cout << "  row " << u << ": expected " << expMat[u] << " vs got " << rowStr(mat[u]) << "\n";
    return 0;
}
