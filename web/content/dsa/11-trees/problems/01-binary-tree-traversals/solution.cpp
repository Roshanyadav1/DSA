// Problem : Binary Tree Traversals - Preorder (LC 144), Inorder (LC 94), Postorder (LC 145)
// Approach: Recursive DFS + iterative versions using an explicit stack.
// Time    : O(n) for every traversal
// Space   : O(h) stack (h = height; O(n) for a skewed tree)
#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

class Solution {
    // ---------- recursive helpers: only the position of push_back differs ----------
    void preRec(TreeNode* n, vector<int>& out) {
        if (!n) return;
        out.push_back(n->val);          // Node
        preRec(n->left, out);           // Left
        preRec(n->right, out);          // Right
    }
    void inRec(TreeNode* n, vector<int>& out) {
        if (!n) return;
        inRec(n->left, out);
        out.push_back(n->val);
        inRec(n->right, out);
    }
    void postRec(TreeNode* n, vector<int>& out) {
        if (!n) return;
        postRec(n->left, out);
        postRec(n->right, out);
        out.push_back(n->val);
    }

public:
    vector<int> preorderRecursive(TreeNode* root)  { vector<int> r; preRec(root, r);  return r; }
    vector<int> inorderRecursive(TreeNode* root)   { vector<int> r; inRec(root, r);   return r; }
    vector<int> postorderRecursive(TreeNode* root) { vector<int> r; postRec(root, r); return r; }

    // ---------- iterative preorder ----------
    vector<int> preorderIterative(TreeNode* root) {
        vector<int> res;
        if (!root) return res;
        stack<TreeNode*> st;
        st.push(root);
        while (!st.empty()) {
            TreeNode* n = st.top(); st.pop();
            res.push_back(n->val);                  // visit immediately
            if (n->right) st.push(n->right);        // right first so that...
            if (n->left) st.push(n->left);          // ...left is processed first (LIFO)
        }
        return res;
    }

    // ---------- iterative inorder ----------
    vector<int> inorderIterative(TreeNode* root) {
        vector<int> res;
        stack<TreeNode*> st;
        TreeNode* cur = root;
        while (cur || !st.empty()) {
            while (cur) {                           // slide down the left spine
                st.push(cur);
                cur = cur->left;
            }
            cur = st.top(); st.pop();               // leftmost unvisited node
            res.push_back(cur->val);
            cur = cur->right;                       // then traverse its right subtree
        }
        return res;
    }

    // ---------- iterative postorder: N-R-L preorder, then reverse => L-R-N ----------
    vector<int> postorderIterative(TreeNode* root) {
        vector<int> res;
        if (!root) return res;
        stack<TreeNode*> st;
        st.push(root);
        while (!st.empty()) {
            TreeNode* n = st.top(); st.pop();
            res.push_back(n->val);
            if (n->left) st.push(n->left);          // left pushed first => right popped first
            if (n->right) st.push(n->right);
        }
        reverse(res.begin(), res.end());
        return res;
    }
};

void print(const string& label, const vector<int>& v) {
    cout << label << "[";
    for (size_t i = 0; i < v.size(); i++) cout << v[i] << (i + 1 < v.size() ? "," : "");
    cout << "]\n";
}

void freeTree(TreeNode* n) {          // postorder delete
    if (!n) return;
    freeTree(n->left);
    freeTree(n->right);
    delete n;
}

int main() {
    Solution sol;

    /*
       Example 1:       1
                      /   \
                     2     3
                    / \     \
                   4   5     6
    */
    TreeNode* root = new TreeNode(1);
    root->left = new TreeNode(2);
    root->right = new TreeNode(3);
    root->left->left = new TreeNode(4);
    root->left->right = new TreeNode(5);
    root->right->right = new TreeNode(6);

    cout << "Example 1\n";
    print("  preorder  (rec)  = ", sol.preorderRecursive(root));    // [1,2,4,5,3,6]
    print("  preorder  (iter) = ", sol.preorderIterative(root));
    print("  inorder   (rec)  = ", sol.inorderRecursive(root));     // [4,2,5,1,3,6]
    print("  inorder   (iter) = ", sol.inorderIterative(root));
    print("  postorder (rec)  = ", sol.postorderRecursive(root));   // [4,5,2,6,3,1]
    print("  postorder (iter) = ", sol.postorderIterative(root));
    freeTree(root);

    // Example 2:  1 -> right 2 -> left 3
    TreeNode* r2 = new TreeNode(1);
    r2->right = new TreeNode(2);
    r2->right->left = new TreeNode(3);
    cout << "Example 2\n";
    print("  preorder  = ", sol.preorderIterative(r2));    // [1,2,3]
    print("  inorder   = ", sol.inorderIterative(r2));     // [1,3,2]
    print("  postorder = ", sol.postorderIterative(r2));   // [3,2,1]
    freeTree(r2);

    // Example 3: empty tree
    cout << "Example 3\n";
    print("  inorder   = ", sol.inorderIterative(nullptr)); // []
    return 0;
}
