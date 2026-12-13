// Problem : Course Schedule (LeetCode 207)
// Approach: Kahn's algorithm (BFS topological sort). Courses whose in-degree drops to 0 can be
//           taken; if every course gets taken there is no cycle. DFS 3-colour version included.
// Time    : O(V + E)
// Space   : O(V + E)
#include <bits/stdc++.h>
using namespace std;

class Solution {
    // colour: 0 = unvisited, 1 = on the current DFS path, 2 = fully processed
    bool hasCycle(int u, const vector<vector<int>>& adj, vector<int>& colour) {
        colour[u] = 1;
        for (int v : adj[u]) {
            if (colour[v] == 1) return true;                       // back edge -> cycle
            if (colour[v] == 0 && hasCycle(v, adj, colour)) return true;
        }
        colour[u] = 2;
        return false;
    }

public:
    bool canFinish(int numCourses, const vector<vector<int>>& prerequisites) {
        vector<vector<int>> adj(numCourses);
        vector<int> indeg(numCourses, 0);
        for (auto& p : prerequisites) {
            adj[p[1]].push_back(p[0]);         // edge b -> a : b must be taken before a
            indeg[p[0]]++;
        }
        queue<int> q;
        for (int c = 0; c < numCourses; c++)
            if (indeg[c] == 0) q.push(c);      // no prerequisites -> can take right away
        int taken = 0;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            taken++;
            for (int v : adj[u])
                if (--indeg[v] == 0) q.push(v);  // u was v's last missing prerequisite
        }
        return taken == numCourses;            // fewer => some courses are stuck in a cycle
    }

    bool canFinishDFS(int numCourses, const vector<vector<int>>& prerequisites) {
        vector<vector<int>> adj(numCourses);
        for (auto& p : prerequisites) adj[p[1]].push_back(p[0]);
        vector<int> colour(numCourses, 0);
        for (int c = 0; c < numCourses; c++)
            if (colour[c] == 0 && hasCycle(c, adj, colour)) return false;
        return true;
    }
};

int main() {
    Solution sol;
    cout << boolalpha;
    vector<pair<int, vector<vector<int>>>> tests = {
        {2, {{1, 0}}},                                   // true
        {2, {{1, 0}, {0, 1}}},                           // false
        {4, {{1, 0}, {2, 0}, {3, 1}, {3, 2}}},           // true
    };
    for (size_t i = 0; i < tests.size(); i++) {
        auto& [n, pre] = tests[i];
        cout << "Example " << i + 1 << ": Kahn = " << sol.canFinish(n, pre)
             << ", DFS = " << sol.canFinishDFS(n, pre) << "\n";
    }
    return 0;
}
