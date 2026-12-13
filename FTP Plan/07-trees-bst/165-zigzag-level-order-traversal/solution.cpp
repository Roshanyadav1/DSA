// #165 Zigzag level order traversal
// Approach: normal BFS; write the i-th popped node of a level at index i
//           (left->right) or sz-1-i (right->left), then flip the direction.
// Time: O(n)   Space: O(w)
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

vector<vector<int>> zigzagLevelOrder(TreeNode* root) {
    vector<vector<int>> ans;
    if (!root) return ans;
    queue<TreeNode*> q;
    q.push(root);
    bool leftToRight = true;
    while (!q.empty()) {
        int sz = q.size();
        vector<int> level(sz);
        for (int i = 0; i < sz; i++) {
            TreeNode* cur = q.front(); q.pop();
            int idx = leftToRight ? i : sz - 1 - i;   // only the write position changes
            level[idx] = cur->val;
            if (cur->left) q.push(cur->left);         // children pushed in normal order
            if (cur->right) q.push(cur->right);
        }
        ans.push_back(level);
        leftToRight = !leftToRight;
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
    cout << "expected [[3],[20,9],[15,7]] vs got "
         << show(zigzagLevelOrder(build({3, 9, 20, N, N, 15, 7}))) << "\n";
    cout << "expected [[1],[3,2],[4,5,6,7]] vs got "
         << show(zigzagLevelOrder(build({1, 2, 3, 4, 5, 6, 7}))) << "\n";
    return 0;
}
