// Problem : DFS Traversal of a Graph (GFG "DFS of Graph") + counting connected components
// Approach: Recursive depth-first search with a visited array; iterative stack version too.
// Time    : O(V + E)
// Space   : O(V)  (visited + recursion/explicit stack)
#include <bits/stdc++.h>
using namespace std;

class Solution {
    void dfs(int u, const vector<vector<int>>& adj, vector<bool>& visited, vector<int>& order) {
        visited[u] = true;                    // enter u
        order.push_back(u);
        for (int v : adj[u])
            if (!visited[v]) dfs(v, adj, visited, order);   // go deeper before trying siblings
    }

public:
    vector<int> dfsOfGraph(const vector<vector<int>>& adj) {
        vector<bool> visited(adj.size(), false);
        vector<int> order;
        dfs(0, adj, visited, order);
        return order;
    }

    // Same order as the recursive version, without recursion
    vector<int> dfsIterative(const vector<vector<int>>& adj) {
        vector<bool> visited(adj.size(), false);
        vector<int> order;
        stack<int> st;
        st.push(0);
        while (!st.empty()) {
            int u = st.top(); st.pop();
            if (visited[u]) continue;         // may have been pushed more than once
            visited[u] = true;
            order.push_back(u);
            // push in reverse so the FIRST neighbour is on top (processed first)
            for (int i = (int)adj[u].size() - 1; i >= 0; i--)
                if (!visited[adj[u][i]]) st.push(adj[u][i]);
        }
        return order;
    }

    int countComponents(int V, const vector<vector<int>>& adj) {
        vector<bool> visited(V, false);
        vector<int> scratch;
        int components = 0;
        for (int s = 0; s < V; s++) {
            if (!visited[s]) {                // s starts a brand-new component
                dfs(s, adj, visited, scratch);
                components++;
            }
        }
        return components;
    }
};

void print(const string& label, const vector<int>& v) {
    cout << label << "[";
    for (size_t i = 0; i < v.size(); i++) cout << v[i] << (i + 1 < v.size() ? ", " : "");
    cout << "]\n";
}

int main() {
    Solution sol;

    // Example 1
    vector<vector<int>> adj1 = {{2, 3, 1}, {0}, {0, 4}, {0}, {2}};
    print("Example 1 DFS (recursive): ", sol.dfsOfGraph(adj1));     // [0, 2, 4, 3, 1]
    print("Example 1 DFS (iterative): ", sol.dfsIterative(adj1));   // [0, 2, 4, 3, 1]

    // Example 2
    vector<vector<int>> adj2 = {{1, 2}, {0, 2, 3}, {0, 1, 3}, {1, 2}};
    print("Example 2 DFS (recursive): ", sol.dfsOfGraph(adj2));     // [0, 1, 2, 3]
    print("Example 2 DFS (iterative): ", sol.dfsIterative(adj2));   // [0, 1, 2, 3]

    // Example 3: components in a disconnected graph
    int V = 5;
    vector<vector<int>> adj3(V);
    for (auto [u, v] : vector<pair<int, int>>{{0, 1}, {2, 3}}) {
        adj3[u].push_back(v);
        adj3[v].push_back(u);
    }
    cout << "Example 3 components: " << sol.countComponents(V, adj3) << "\n";  // 3
    return 0;
}
