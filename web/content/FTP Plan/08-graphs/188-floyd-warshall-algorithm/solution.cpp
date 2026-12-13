// #188 Floyd-Warshall algorithm
// Approach: DP over allowed intermediate vertices: for k, for i, for j:
//           d[i][j] = min(d[i][j], d[i][k] + d[k][j]). k must be the outer loop.
// Time: O(n^3)   Space: O(1) extra (in place)
#include <bits/stdc++.h>
using namespace std;

void floydWarshall(vector<vector<int>>& d) {
    int n = d.size();
    const int INF = INT_MAX;
    for (auto& row : d) for (int& x : row) if (x == -1) x = INF;   // -1 means no edge
    for (int k = 0; k < n; k++)
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                if (d[i][k] != INF && d[k][j] != INF && d[i][k] + d[k][j] < d[i][j])
                    d[i][j] = d[i][k] + d[k][j];   // route i -> k -> j is shorter
    for (auto& row : d) for (int& x : row) if (x == INF) x = -1;
}

string str(const vector<vector<int>>& g) {
    string s = "[";
    for (size_t i = 0; i < g.size(); i++) {
        s += (i ? ",[" : "[");
        for (size_t j = 0; j < g[i].size(); j++) s += (j ? "," : "") + to_string(g[i][j]);
        s += "]";
    }
    return s + "]";
}

int main() {
    vector<vector<int>> mat = {{0, 3, -1, 7}, {8, 0, 2, -1}, {5, -1, 0, 1}, {2, -1, -1, 0}};
    floydWarshall(mat);
    cout << "expected [[0,3,5,6],[5,0,2,3],[3,6,0,1],[2,5,7,0]] vs got " << str(mat) << "\n";

    vector<vector<int>> mat2 = {{0, 4}, {-1, 0}};   // no path 1 -> 0
    floydWarshall(mat2);
    cout << "expected [[0,4],[-1,0]] vs got " << str(mat2) << "\n";
    return 0;
}
