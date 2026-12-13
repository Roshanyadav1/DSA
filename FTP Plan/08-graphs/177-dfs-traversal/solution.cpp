// #177 DFS traversal
// Approach: recursive DFS with a visited array (plus an iterative stack version).
// Time: O(V + E)   Space: O(V)
#include <bits/stdc++.h>
using namespace std;

void dfs(int u, const vector<vector<int>>& adj, vector<bool>& visited, vector<int>& order) {
    visited[u] = true;           // mark on entry
    order.push_back(u);
    for (int v : adj[u])
        if (!visited[v]) dfs(v, adj, visited, order);
}

vector<int> dfsOfGraph(int V, const vector<vector<int>>& adj) {
    vector<bool> visited(V, false);
    vector<int> order;
    dfs(0, adj, visited, order);
    return order;
}

vector<int> dfsIterative(int V, const vector<vector<int>>& adj) {
    vector<bool> visited(V, false);
    vector<int> order;
    stack<int> st;
    st.push(0);
    while (!st.empty()) {
        int u = st.top(); st.pop();
        if (visited[u]) continue;   // a node can be pushed several times; process once
        visited[u] = true;
        order.push_back(u);
        for (int i = (int)adj[u].size() - 1; i >= 0; i--)   // reverse so the first neighbour is popped first
            if (!visited[adj[u][i]]) st.push(adj[u][i]);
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
    cout << "expected [0,2,4,3,1] vs got " << str(dfsOfGraph(5, adj)) << "\n";
    cout << "iterative expected [0,2,4,3,1] vs got " << str(dfsIterative(5, adj)) << "\n";
    return 0;
}
