// #174 Range sum of BST
// Approach: DFS that prunes using BST order: val < low -> only right subtree can
//           help; val > high -> only left; otherwise count it and go both ways.
// Time: O(h + m) typical, O(n) worst   Space: O(h)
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

long long rangeSumBST(TreeNode* root, int low, int high) {
    if (!root) return 0;
    if (root->val < low) return rangeSumBST(root->right, low, high);   // left side is even smaller
    if (root->val > high) return rangeSumBST(root->left, low, high);   // right side is even larger
    return root->val + rangeSumBST(root->left, low, high) + rangeSumBST(root->right, low, high);
}

int main() {
    /*
            10
           /  \
          5    15
         / \     \
        3   7     18
    */
    TreeNode* root = build({10, 5, 15, 3, 7, N, 18});
    cout << "expected 32 vs got " << rangeSumBST(root, 7, 15) << "\n";
    TreeNode* root2 = build({10, 5, 15, 3, 7, 13, 18, 1, N, 6});
    cout << "expected 23 vs got " << rangeSumBST(root2, 6, 10) << "\n";
    cout << "expected 0 vs got " << rangeSumBST(root, 100, 200) << " (range outside)\n";
    return 0;
}
