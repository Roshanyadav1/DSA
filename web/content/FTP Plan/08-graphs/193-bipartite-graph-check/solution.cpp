// #193 Bipartite graph check
// Approach: BFS 2-colouring from every uncoloured vertex; neighbours get the opposite colour, and
//           an edge with equal colours at both ends (odd cycle) means not bipartite.
// Time: O(V + E)   Space: O(V)
#include <bits/stdc++.h>
using namespace std;

bool isBipartite(const vector<vector<int>>& graph) {
    int n = graph.size();
    vector<int> color(n, -1);
    for (int s = 0; s < n; s++) {
        if (color[s] != -1) continue;         // already coloured in an earlier component
        color[s] = 0;
        queue<int> q;
        q.push(s);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (int v : graph[u]) {
                if (color[v] == -1) {
                    color[v] = 1 - color[u];  // forced to the opposite side
                    q.push(v);
                } else if (color[v] == color[u]) {
                    return false;             // edge inside one set
                }
            }
        }
    }
    return true;
}

int main() {
    cout << boolalpha;
    cout << "expected true vs got " << isBipartite({{1, 3}, {0, 2}, {1, 3}, {0, 2}}) << "\n";
    cout << "expected false vs got " << isBipartite({{1, 2, 3}, {0, 2}, {0, 1, 3}, {0, 2}}) << "\n";
    return 0;
}
