// #151 Level order traversal
// Approach: BFS with a queue; freeze q.size() at the start of each round so
//           exactly one level is processed per round.
// Time: O(n)   Space: O(w) where w = max width of the tree
#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

const int N = INT_MIN;  // marks a missing child in level-order input

// Build a tree from LeetCode-style level order ([3,9,20,null,null,15,7]).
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

vector<vector<int>> levelOrder(TreeNode* root) {
    vector<vector<int>> ans;
    if (!root) return ans;
    queue<TreeNode*> q;
    q.push(root);
    while (!q.empty()) {
        int sz = q.size();               // nodes of the current level only
        vector<int> level;
        for (int i = 0; i < sz; i++) {
            TreeNode* cur = q.front(); q.pop();
            level.push_back(cur->val);
            if (cur->left) q.push(cur->left);   // children belong to the next level
            if (cur->right) q.push(cur->right);
        }
        ans.push_back(level);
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
            3
           / \
          9   20
             /  \
            15   7
    */
    TreeNode* root = build({3, 9, 20, N, N, 15, 7});
    cout << "expected [[3],[9,20],[15,7]] vs got " << show(levelOrder(root)) << "\n";
    cout << "expected [] vs got " << show(levelOrder(nullptr)) << "\n";
    return 0;
}
