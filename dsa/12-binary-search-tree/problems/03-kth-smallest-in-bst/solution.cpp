// Problem : Kth Smallest Element in a BST (LeetCode 230)
// Approach: Iterative inorder traversal (sorted order for a BST); stop at the k-th visit.
// Time    : O(h + k)
// Space   : O(h)
#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

class Solution {
public:
    int kthSmallest(TreeNode* root, int k) {
        stack<TreeNode*> st;
        TreeNode* cur = root;
        while (cur || !st.empty()) {
            while (cur) {                 // push the whole left spine
                st.push(cur);
                cur = cur->left;
            }
            TreeNode* node = st.top(); st.pop();   // next smallest value
            if (--k == 0) return node->val;        // k-th visit -> answer
            cur = node->right;                     // continue with the right subtree
        }
        return -1;                                 // unreachable when 1 <= k <= n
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

    /*
       Example 1:   3
                   / \
                  1   4
                   \
                    2
    */
    TreeNode* a = new TreeNode(3);
    a->left = new TreeNode(1);
    a->right = new TreeNode(4);
    a->left->right = new TreeNode(2);
    cout << "Example 1 (k=1): " << sol.kthSmallest(a, 1) << "\n";   // 1
    freeTree(a);

    /*
       Example 2:       5
                       / \
                      3   6
                     / \
                    2   4
                   /
                  1
    */
    TreeNode* b = new TreeNode(5);
    b->left = new TreeNode(3);
    b->right = new TreeNode(6);
    b->left->left = new TreeNode(2);
    b->left->right = new TreeNode(4);
    b->left->left->left = new TreeNode(1);
    cout << "Example 2 (k=3): " << sol.kthSmallest(b, 3) << "\n";   // 3
    cout << "Example 2 (k=6): " << sol.kthSmallest(b, 6) << "\n";   // 6
    freeTree(b);
    return 0;
}
