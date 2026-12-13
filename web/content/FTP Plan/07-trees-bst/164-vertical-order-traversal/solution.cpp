// #164 Vertical order traversal (LeetCode 987 rules)
// Approach: BFS assigning (row, col) to every node; group by col in an ordered map,
//           then sort each column by (row, value).
// Time: O(n log n)   Space: O(n)
#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

const int N = INT_MIN;  // marks a missing child in level-order input

TreeNode* build(const vector<int>& a) {
    if (a.empty() || a[0] == N) return nullptr;
    TreeNode* root = new TreeNode(a[0]);
    queue<TreeNode*> q;
    q.push(root);
    size_t i = 1;
    while (!q.empty() && i < a.size()) {
        TreeNode* cur = q.front(); q.pop();
        if (i < a.size() && a[i] != N) { cur->left = new TreeNode(a[i]); q.push(cur->left); }
        i++;
        if (i < a.size() && a[i] != N) { cur->right = new TreeNode(a[i]); q.push(cur->right); }
        i++;
    }
    return root;
}

vector<vector<int>> verticalTraversal(TreeNode* root) {
    vector<vector<int>> ans;
    if (!root) return ans;
    map<int, vector<pair<int, int>>> cols;               // col -> list of (row, val)
    queue<tuple<TreeNode*, int, int>> q;                 // node, row, col
    q.push({root, 0, 0});
    while (!q.empty()) {
        auto [node, row, col] = q.front(); q.pop();
        cols[col].push_back({row, node->val});
        if (node->left) q.push({node->left, row + 1, col - 1});
        if (node->right) q.push({node->right, row + 1, col + 1});
    }
    for (auto& [col, items] : cols) {                    // map iterates cols left -> right
        sort(items.begin(), items.end());                // by row, then by value
        vector<int> column;
        for (auto& [row, v] : items) column.push_back(v);
        ans.push_back(column);
    }
    return ans;
}

string show(const vector<vector<int>>& v) {
    string s = "[";
    for (size_t i = 0; i < v.size(); i++) {
        s += (i ? ",[" : "[");
        for (size_t j = 0; j < v[i].size(); j++) s += (j ? "," : "") + to_string(v[i][j]);
        s += "]";
    }
    return s + "]";
}

int main() {
    /*
                  1
              2       3
            4   5   6   7     (5 and 6 share row 2, col 0)
    */
    cout << "expected [[4],[2],[1,5,6],[3],[7]] vs got "
         << show(verticalTraversal(build({1, 2, 3, 4, 5, 6, 7}))) << "\n";
    cout << "expected [[9],[3,15],[20],[7]] vs got "
         << show(verticalTraversal(build({3, 9, 20, N, N, 15, 7}))) << "\n";
    return 0;
}
