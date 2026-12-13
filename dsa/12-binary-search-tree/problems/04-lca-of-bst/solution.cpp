// Problem : Lowest Common Ancestor of a Binary Search Tree (LeetCode 235)
// Approach: Walk down from the root: if p and q are both smaller go left, both larger go
//           right, otherwise the current node is the split point (LCA).
// Time    : O(h)
// Space   : O(1)
#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

class Solution {
public:
    TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) {
        TreeNode* cur = root;
        while (cur) {
            if (p->val < cur->val && q->val < cur->val) cur = cur->left;        // both on the left
            else if (p->val > cur->val && q->val > cur->val) cur = cur->right;  // both on the right
            else return cur;              // they split here (or cur is p or q)
        }
        return nullptr;                   // unreachable when p and q exist
    }
};

// Locate the node holding value v (so we can pass real node pointers as p and q)
TreeNode* find(TreeNode* root, int v) {
    while (root && root->val != v) root = v < root->val ? root->left : root->right;
    return root;
}

void freeTree(TreeNode* n) {
    if (!n) return;
    freeTree(n->left);
    freeTree(n->right);
    delete n;
}

int main() {
    /*
                  6
                /   \
               2     8
              / \   / \
             0   4 7   9
                / \
               3   5
    */
    // build the example tree by hand
    TreeNode* root = new TreeNode(6);
    root->left = new TreeNode(2);
    root->right = new TreeNode(8);
    root->left->left = new TreeNode(0);
    root->left->right = new TreeNode(4);
    root->right->left = new TreeNode(7);
    root->right->right = new TreeNode(9);
    root->left->right->left = new TreeNode(3);
    root->left->right->right = new TreeNode(5);

    Solution sol;
    auto lca = [&](int a, int b) { return sol.lowestCommonAncestor(root, find(root, a), find(root, b))->val; };
    cout << "LCA(2, 8) = " << lca(2, 8) << "\n";   // 6
    cout << "LCA(2, 4) = " << lca(2, 4) << "\n";   // 2
    cout << "LCA(3, 5) = " << lca(3, 5) << "\n";   // 4
    cout << "LCA(0, 5) = " << lca(0, 5) << "\n";   // 2
    freeTree(root);
    return 0;
}
