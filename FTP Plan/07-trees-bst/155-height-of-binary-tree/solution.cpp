// #155 Height of binary tree
// Approach: postorder recursion, height(node) = 1 + max(height(left), height(right)),
//           height(null) = 0 (counting nodes). Edge-count height = node-count - 1.
// Time: O(n)   Space: O(h) recursion stack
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

int height(TreeNode* root) {
    if (!root) return 0;                    // empty tree contributes 0 nodes
    int lh = height(root->left);
    int rh = height(root->right);
    return 1 + max(lh, rh);                 // this node + taller subtree
}

int main() {
    /*
            1
           / \
          2   3
         / \
        4   5
    */
    TreeNode* root = build({1, 2, 3, 4, 5});
    cout << "expected 3 vs got " << height(root) << " (nodes)\n";
    cout << "expected 2 vs got " << height(root) - 1 << " (edges)\n";
    cout << "expected 0 vs got " << height(nullptr) << " (empty tree)\n";
    return 0;
}
