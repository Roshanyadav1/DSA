// Problem : Insert into a Binary Search Tree (LeetCode 701)
// Approach: Follow the search path for val; the null spot where the search ends is where
//           the new leaf goes. Recursive + iterative versions.
// Time    : O(h)  (O(log n) balanced, O(n) skewed)
// Space   : O(h) recursive, O(1) iterative
#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

class Solution {
public:
    // Recursive: returns the root of the subtree after insertion
    TreeNode* insertIntoBST(TreeNode* root, int val) {
        if (!root) return new TreeNode(val);                 // empty spot: new leaf lives here
        if (val < root->val) root->left = insertIntoBST(root->left, val);  // reattach!
        else                 root->right = insertIntoBST(root->right, val);
        return root;
    }

    // Iterative: walk down, remember the parent, attach at the null child
    TreeNode* insertIntoBSTIterative(TreeNode* root, int val) {
        TreeNode* node = new TreeNode(val);
        if (!root) return node;
        TreeNode* cur = root;
        while (true) {
            if (val < cur->val) {
                if (!cur->left) { cur->left = node; break; }    // found the empty slot
                cur = cur->left;
            } else {
                if (!cur->right) { cur->right = node; break; }
                cur = cur->right;
            }
        }
        return root;
    }
};

// Level-order print with "null" placeholders (trailing nulls trimmed), LeetCode style
void printTree(TreeNode* root) {
    vector<string> out;
    queue<TreeNode*> q;
    q.push(root);
    while (!q.empty()) {
        TreeNode* n = q.front(); q.pop();
        if (!n) { out.push_back("null"); continue; }
        out.push_back(to_string(n->val));
        q.push(n->left);
        q.push(n->right);
    }
    while (!out.empty() && out.back() == "null") out.pop_back();
    cout << "[";
    for (size_t i = 0; i < out.size(); i++) cout << out[i] << (i + 1 < out.size() ? "," : "");
    cout << "]\n";
}

void inorder(TreeNode* n) {
    if (!n) return;
    inorder(n->left);
    cout << n->val << " ";
    inorder(n->right);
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
       Example 1:     4
                     / \
                    2   7
                   / \
                  1   3
    */
    TreeNode* root = new TreeNode(4);
    root->left = new TreeNode(2);
    root->right = new TreeNode(7);
    root->left->left = new TreeNode(1);
    root->left->right = new TreeNode(3);
    root = sol.insertIntoBST(root, 5);
    cout << "Example 1: "; printTree(root);                 // [4,2,7,1,3,5]
    cout << "  inorder (sorted): "; inorder(root); cout << "\n";
    freeTree(root);

    // Example 2: build [40,20,60,10,30,50,70] by hand, then insert 25 iteratively
    TreeNode* r2 = new TreeNode(40);
    r2->left = new TreeNode(20);
    r2->right = new TreeNode(60);
    r2->left->left = new TreeNode(10);
    r2->left->right = new TreeNode(30);
    r2->right->left = new TreeNode(50);
    r2->right->right = new TreeNode(70);
    r2 = sol.insertIntoBSTIterative(r2, 25);
    cout << "Example 2: "; printTree(r2);                   // [40,20,60,10,30,50,70,null,null,25]
    freeTree(r2);

    // Example 3: empty tree
    TreeNode* r3 = sol.insertIntoBST(nullptr, 5);
    cout << "Example 3: "; printTree(r3);                   // [5]
    freeTree(r3);
    return 0;
}
