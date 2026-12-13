// #126 Hamiltonian path problem
// Approach: backtracking from every start vertex; extend the path to unvisited neighbours,
//           succeed when the path holds all N vertices. Bitmask DP shown as a cross-check.
// Time: O(N!) worst case (DP: O(2^N * N^2))   Space: O(N^2) adjacency + O(N) recursion
#include <bits/stdc++.h>
using namespace std;

class Hamiltonian {
    int n = 0;
    vector<vector<bool>> adj;
    vector<bool> vis;

    bool dfs(int u, int count, vector<int>& path) {
        if (count == n) return true;                // every vertex is on the path
        for (int v = 1; v <= n; v++) {
            if (!adj[u][v] || vis[v]) continue;
            vis[v] = true;
            path.push_back(v);
            if (dfs(v, count + 1, path)) return true;
            path.pop_back();                        // backtrack
            vis[v] = false;
        }
        return false;
    }

public:
    bool findPath(int N, const vector<pair<int, int>>& edges, vector<int>& path) {
        n = N;
        adj.assign(n + 1, vector<bool>(n + 1, false));
        for (auto [a, b] : edges)
            if (a != b) adj[a][b] = adj[b][a] = true;   // ignore self-loops
        for (int s = 1; s <= n; s++) {                  // the path may start anywhere
            vis.assign(n + 1, false);
            vis[s] = true;
            path = {s};
            if (dfs(s, 1, path)) return true;
        }
        path.clear();
        return false;
    }
};

// dp[mask][v]: some simple path visits exactly the vertices in mask (0-indexed) and ends at v
bool hamiltonianDP(int n, const vector<pair<int, int>>& edges) {
    vector<vector<bool>> adj(n, vector<bool>(n, false));
    for (auto [a, b] : edges) adj[a - 1][b - 1] = adj[b - 1][a - 1] = true;
    vector<vector<bool>> dp(1 << n, vector<bool>(n, false));
    for (int v = 0; v < n; v++) dp[1 << v][v] = true;
    for (int mask = 1; mask < (1 << n); mask++)
        for (int v = 0; v < n; v++) {
            if (!dp[mask][v]) continue;
            for (int w = 0; w < n; w++)
                if (adj[v][w] && !(mask >> w & 1)) dp[mask | 1 << w][w] = true;
        }
    for (int v = 0; v < n; v++)
        if (dp[(1 << n) - 1][v]) return true;
    return false;
}

int main() {
    Hamiltonian h;
    struct Test { int n; vector<pair<int, int>> edges; bool expected; };
    vector<Test> tests = {
        {4, {{1, 2}, {2, 3}, {3, 4}, {2, 4}}, true},
        {4, {{1, 2}, {2, 3}, {2, 4}}, false},
        {5, {{1, 2}, {2, 3}, {3, 4}, {4, 5}, {5, 1}, {1, 3}}, true},
    };
    cout << boolalpha;
    for (auto& t : tests) {
        vector<int> path;
        bool got = h.findPath(t.n, t.edges, path);
        cout << "N = " << t.n << ": expected " << t.expected << " vs got " << got
             << " (DP " << hamiltonianDP(t.n, t.edges) << ")";
        if (got) {
            cout << "  path";
            for (int v : path) cout << ' ' << v;
        }
        cout << "\n";
    }
    return 0;
}
