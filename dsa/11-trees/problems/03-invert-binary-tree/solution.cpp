// Problem : Invert Binary Tree (LeetCode 226)
// Approach: Recursive DFS - swap the children of every node (preorder). BFS version included.
// Time    : O(n)
// Space   : O(h) recursion / O(w) for BFS
#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

class Solution {
public:
    TreeNode* invertTree(TreeNode* root) {
        if (!root) return nullptr;             // nothing to invert
        swap(root->left, root->right);         // mirror this node
        invertTree(root->left);                // mirror the (new) left subtree
        invertTree(root->right);               // mirror the (new) right subtree
        return root;
    }

    TreeNode* invertTreeBFS(TreeNode* root) {
        if (!root) return nullptr;
        queue<TreeNode*> q;
        q.push(root);
        while (!q.empty()) {
            TreeNode* n = q.front(); q.pop();
            swap(n->left, n->right);           // each node swapped exactly once
            if (n->left) q.push(n->left);
            if (n->right) q.push(n->right);
        }
        return root;
    }
};

// Level-order print, e.g. [4,7,2,9,6,3,1] (nulls are skipped for readability)
void printLevelOrder(TreeNode* root) {
    cout << "[";
    if (root) {
        queue<TreeNode*> q;
        q.push(root);
        bool first = true;
        while (!q.empty()) {
            TreeNode* n = q.front(); q.pop();
            cout << (first ? "" : ",") << n->val;
            first = false;
            if (n->left) q.push(n->left);
            if (n->right) q.push(n->right);
        }
    }
    cout << "]\n";
}

void freeTree(TreeNode* n) {
    if (!n) return;
    freeTree(n->left);
    freeTree(n->right);
    delete n;
}

int main() {
    Solution sol;

    /*
       Example 1:        4
                       /   \
                      2     7
                     / \   / \
                    1   3 6   9
    */
    TreeNode* root = new TreeNode(4);
    root->left = new TreeNode(2);
    root->right = new TreeNode(7);
    root->left->left = new TreeNode(1);
    root->left->right = new TreeNode(3);
    root->right->left = new TreeNode(6);
    root->right->right = new TreeNode(9);
    cout << "Before:    "; printLevelOrder(root);       // [4,2,7,1,3,6,9]
    sol.invertTree(root);
    cout << "Inverted:  "; printLevelOrder(root);       // [4,7,2,9,6,3,1]
    sol.invertTreeBFS(root);                            // invert again -> original
    cout << "Re-invert: "; printLevelOrder(root);       // [4,2,7,1,3,6,9]
    freeTree(root);

    // Example 2: [2,1,3] -> [2,3,1]
    TreeNode* r2 = new TreeNode(2);
    r2->left = new TreeNode(1);
    r2->right = new TreeNode(3);
    cout << "Example 2: "; printLevelOrder(sol.invertTree(r2));   // [2,3,1]
    freeTree(r2);

    // Example 3: empty
    cout << "Example 3: "; printLevelOrder(sol.invertTree(nullptr)); // []
    return 0;
}
