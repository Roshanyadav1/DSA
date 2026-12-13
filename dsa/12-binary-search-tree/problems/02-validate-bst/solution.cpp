// Problem : Validate Binary Search Tree (LeetCode 98)
// Approach: Pass an open interval (low, high) down the tree; every node must lie strictly
//           inside it. Uses long long bounds so INT_MIN/INT_MAX node values work.
//           Also includes the inorder "strictly increasing" check.
// Time    : O(n)
// Space   : O(h)
#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

class Solution {
    bool valid(TreeNode* node, long long low, long long high) {
        if (!node) return true;                               // empty subtree is a BST
        if (node->val <= low || node->val >= high) return false;  // outside allowed range
        // left subtree must be < node->val, right subtree must be > node->val
        return valid(node->left, low, node->val) && valid(node->right, node->val, high);
    }

public:
    bool isValidBST(TreeNode* root) { return valid(root, LLONG_MIN, LLONG_MAX); }

    // Alternative: iterative inorder must be strictly increasing
    bool isValidBSTInorder(TreeNode* root) {
        stack<TreeNode*> st;
        TreeNode* cur = root;
        TreeNode* prev = nullptr;                             // previously visited node
        while (cur || !st.empty()) {
            while (cur) { st.push(cur); cur = cur->left; }
            cur = st.top(); st.pop();
            if (prev && cur->val <= prev->val) return false;  // order broken
            prev = cur;
            cur = cur->right;
        }
        return true;
    }
};

void freeTree(TreeNode* n) {
    if (!n) return;
    freeTree(n->left);
    freeTree(n->right);
    delete n;
}

int main() {
    Solution sol;
    cout << boolalpha;

    // Example 1: [2,1,3]
    TreeNode* a = new TreeNode(2);
    a->left = new TreeNode(1);
    a->right = new TreeNode(3);
    cout << "Example 1: " << sol.isValidBST(a) << " / " << sol.isValidBSTInorder(a) << "\n";  // true
    freeTree(a);

    // Example 2: [5,1,4,null,null,3,6]
    TreeNode* b = new TreeNode(5);
    b->left = new TreeNode(1);
    b->right = new TreeNode(4);
    b->right->left = new TreeNode(3);
    b->right->right = new TreeNode(6);
    cout << "Example 2: " << sol.isValidBST(b) << " / " << sol.isValidBSTInorder(b) << "\n";  // false
    freeTree(b);

    // Example 3: [5,4,6,null,null,3,7] - only a grandparent check catches 3
    TreeNode* c = new TreeNode(5);
    c->left = new TreeNode(4);
    c->right = new TreeNode(6);
    c->right->left = new TreeNode(3);
    c->right->right = new TreeNode(7);
    cout << "Example 3: " << sol.isValidBST(c) << " / " << sol.isValidBSTInorder(c) << "\n";  // false
    freeTree(c);

    // Edge case: INT_MAX as a node value
    TreeNode* d = new TreeNode(INT_MAX);
    cout << "Edge [2147483647]: " << sol.isValidBST(d) << "\n";                             // true
    freeTree(d);
    return 0;
}
