// #192 Course schedule problem
// Approach: edge b -> a for each [a, b]; Kahn's topological sort. All courses can be finished iff
//           every course gets taken (no cycle). The order answers Course Schedule II.
// Time: O(V + E)   Space: O(V + E)
#include <bits/stdc++.h>
using namespace std;

vector<int> findOrder(int n, const vector<vector<int>>& prereq) {
    vector<vector<int>> adj(n);
    vector<int> indeg(n, 0), order;
    for (auto& p : prereq) { adj[p[1]].push_back(p[0]); indeg[p[0]]++; }   // b must come before a
    queue<int> q;
    for (int i = 0; i < n; i++) if (indeg[i] == 0) q.push(i);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        order.push_back(u);
        for (int v : adj[u]) if (--indeg[v] == 0) q.push(v);   // v's prerequisites all done
    }
    if ((int)order.size() < n) return {};                     // cycle: impossible
    return order;
}

bool canFinish(int n, const vector<vector<int>>& prereq) {
    return (int)findOrder(n, prereq).size() == n;
}

string str(const vector<int>& v) {
    string s = "[";
    for (size_t i = 0; i < v.size(); i++) s += (i ? "," : "") + to_string(v[i]);
    return s + "]";
}

int main() {
    vector<vector<int>> p1 = {{1, 0}, {2, 0}, {3, 1}, {3, 2}};
    vector<vector<int>> p2 = {{1, 0}, {0, 1}};
    cout << boolalpha;
    cout << "expected true vs got " << canFinish(4, p1) << "\n";
    cout << "order expected [0,1,2,3] vs got " << str(findOrder(4, p1)) << "\n";
    cout << "expected false vs got " << canFinish(2, p2) << "\n";
    return 0;
}
