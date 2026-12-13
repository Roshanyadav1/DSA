// #199 Minimum time to collect all apples in a tree
// Approach: post-order DFS; the edge into child v is walked twice iff v's subtree has an apple.
// Time: O(n)   Space: O(n)
#include <bits/stdc++.h>
using namespace std;

int dfs(int u, int parent, const vector<vector<int>>& adj, const vector<bool>& hasApple) {
    int total = 0;
    for (int v : adj[u]) {
        if (v == parent) continue;           // undirected tree: don't walk back up
        int t = dfs(v, u, adj, hasApple);
        if (t > 0 || hasApple[v]) total += t + 2;   // need to go down to v and come back
    }
    return total;
}

int minTime(int n, const vector<vector<int>>& edges, const vector<bool>& hasApple) {
    vector<vector<int>> adj(n);
    for (auto& e : edges) { adj[e[0]].push_back(e[1]); adj[e[1]].push_back(e[0]); }
    return dfs(0, -1, adj, hasApple);
}

int main() {
    vector<vector<int>> edges = {{0, 1}, {0, 2}, {1, 4}, {1, 5}, {2, 3}, {2, 6}};
    cout << "expected 8 vs got " << minTime(7, edges, {false, false, true, false, true, true, false}) << "\n";
    cout << "expected 6 vs got " << minTime(7, edges, {false, false, true, false, false, true, false}) << "\n";
    cout << "expected 0 vs got " << minTime(7, edges, {false, false, false, false, false, false, false}) << "\n";
    return 0;
}
