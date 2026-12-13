// #129 M Coloring Problem (Graph + Backtracking)
// Approach: color vertices 0..V-1 in order; try each color not used by an adjacent vertex; backtrack on dead ends.
// Time: O(m^V) worst case   Space: O(V + E) graph + O(V) colors/recursion
#include <bits/stdc++.h>
using namespace std;

class MColoring {
    vector<vector<int>> adj;
    vector<int> color;          // 0 = uncolored, otherwise 1..m
    int m = 0;

    bool safe(int v, int c) const {
        for (int u : adj[v])
            if (color[u] == c) return false;   // a neighbour already has color c
        return true;
    }

    bool solve(int v) {
        if (v == (int)adj.size()) return true; // every vertex colored
        for (int c = 1; c <= m; c++) {
            if (!safe(v, c)) continue;
            color[v] = c;
            if (solve(v + 1)) return true;
            color[v] = 0;                      // backtrack
        }
        return false;
    }

public:
    bool graphColoring(int V, const vector<pair<int, int>>& edges, int colors, vector<int>& out) {
        adj.assign(V, {});
        for (auto [a, b] : edges) {
            adj[a].push_back(b);
            adj[b].push_back(a);
        }
        m = colors;
        color.assign(V, 0);
        bool ok = solve(0);
        out = color;
        return ok;
    }
};

int main() {
    MColoring mc;
    vector<pair<int, int>> edges = {{0, 1}, {1, 2}, {2, 3}, {3, 0}, {0, 2}};
    cout << boolalpha;
    for (auto [m, expected] : vector<pair<int, bool>>{{3, true}, {2, false}}) {
        vector<int> col;
        bool got = mc.graphColoring(4, edges, m, col);
        cout << "m = " << m << ": expected " << expected << " vs got " << got;
        if (got) {
            cout << "  colors [";
            for (size_t i = 0; i < col.size(); i++) cout << (i ? ", " : "") << col[i];
            cout << "] (expected [1, 2, 3, 2])";
        }
        cout << "\n";
    }
    return 0;
}
