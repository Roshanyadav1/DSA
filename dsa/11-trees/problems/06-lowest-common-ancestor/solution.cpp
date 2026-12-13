// Problem : Lowest Common Ancestor of a Binary Tree (LeetCode 236)
// Approach: Postorder recursion. Return p/q when found; the first node that receives a
//           non-null answer from BOTH subtrees is the split point = LCA.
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
public:
    TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) {
        // found nothing, or found one of the targets: report it upward
        if (!root || root == p || root == q) return root;
        TreeNode* left = lowestCommonAncestor(root->left, p, q);
        TreeNode* right = lowestCommonAncestor(root->right, p, q);
        if (left && right) return root;          // p and q are in different subtrees
        return left ? left : right;              // propagate whichever side found something
    }
};

void freeTree(TreeNode* n) {
    if (!n) return;
    freeTree(n->left);
    freeTree(n->right);
    delete n;
}

int main() {
    /*
                    3
                 /     \
                5       1
               / \     / \
              6   2   0   8
                 / \
                7   4
    */
    TreeNode* n3 = new TreeNode(3);
    TreeNode* n5 = new TreeNode(5);
    TreeNode* n1 = new TreeNode(1);
    TreeNode* n6 = new TreeNode(6);
    TreeNode* n2 = new TreeNode(2);
    TreeNode* n0 = new TreeNode(0);
    TreeNode* n8 = new TreeNode(8);
    TreeNode* n7 = new TreeNode(7);
    TreeNode* n4 = new TreeNode(4);
    n3->left = n5; n3->right = n1;
    n5->left = n6; n5->right = n2;
    n1->left = n0; n1->right = n8;
    n2->left = n7; n2->right = n4;

    Solution sol;
    cout << "LCA(5, 1) = " << sol.lowestCommonAncestor(n3, n5, n1)->val << "\n";  // 3
    cout << "LCA(5, 4) = " << sol.lowestCommonAncestor(n3, n5, n4)->val << "\n";  // 5
    cout << "LCA(7, 8) = " << sol.lowestCommonAncestor(n3, n7, n8)->val << "\n";  // 3
    cout << "LCA(7, 4) = " << sol.lowestCommonAncestor(n3, n7, n4)->val << "\n";  // 2
    freeTree(n3);
    return 0;
}
