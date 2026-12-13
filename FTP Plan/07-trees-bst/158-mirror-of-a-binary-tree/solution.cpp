// #158 Mirror of a binary tree
// Approach: at every node swap left and right, then mirror both subtrees (preorder).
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

// Level order values (no null markers) for printing.
string levelString(TreeNode* root) {
    string s = "[";
    queue<TreeNode*> q;
    if (root) q.push(root);
    bool first = true;
    while (!q.empty()) {
        TreeNode* cur = q.front(); q.pop();
        s += (first ? "" : ",") + to_string(cur->val);
        first = false;
        if (cur->left) q.push(cur->left);
        if (cur->right) q.push(cur->right);
    }
    return s + "]";
}

TreeNode* mirror(TreeNode* root) {
    if (!root) return nullptr;
    swap(root->left, root->right);   // flip this level
    mirror(root->left);              // then flip inside each subtree
    mirror(root->right);
    return root;
}

int main() {
    /*
          4                    4
        /   \                /   \
       2     7     ==>      7     2
      / \   / \            / \   / \
     1   3 6   9          9   6 3   1
    */
    TreeNode* root = build({4, 2, 7, 1, 3, 6, 9});
    cout << "expected [4,7,2,9,6,3,1] vs got " << levelString(mirror(root)) << "\n";
    cout << "expected [] vs got " << levelString(mirror(nullptr)) << "\n";
    return 0;
}
