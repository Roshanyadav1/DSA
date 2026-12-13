// #176 BFS traversal
// Approach: queue + visited array; mark a node visited when it is pushed so it is queued once.
// Time: O(V + E)   Space: O(V)
#include <bits/stdc++.h>
using namespace std;

vector<int> bfsOfGraph(int V, const vector<vector<int>>& adj) {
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
                visited[v] = true;   // mark on push, not on pop
                q.push(v);
            }
        }
    }
    return order;
}

string str(const vector<int>& v) {
    string s = "[";
    for (size_t i = 0; i < v.size(); i++) s += (i ? "," : "") + to_string(v[i]);
    return s + "]";
}

int main() {
    vector<vector<int>> adj = {{2, 3, 1}, {0}, {0, 4}, {0}, {2}};
    cout << "expected [0,2,3,1,4] vs got " << str(bfsOfGraph(5, adj)) << "\n";

    vector<vector<int>> adj2 = {{1, 2}, {0, 2, 3}, {0, 1, 3}, {1, 2}};
    cout << "expected [0,1,2,3] vs got " << str(bfsOfGraph(4, adj2)) << "\n";
    return 0;
}
