// Problem : Diameter of Binary Tree (LeetCode 543)
// Approach: One postorder pass. height(node) returns the height in nodes and, on the way,
//           updates best = max(best, leftHeight + rightHeight) (= edges of path through node).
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
    int best = 0;                                 // longest path found so far (edges)

    int height(TreeNode* node) {
        if (!node) return 0;
        int L = height(node->left);               // deepest chain on the left (nodes)
        int R = height(node->right);              // deepest chain on the right (nodes)
        best = max(best, L + R);                  // path that "turns" at this node
        return 1 + max(L, R);                     // parent can extend only one branch
    }

public:
    int diameterOfBinaryTree(TreeNode* root) {
        best = 0;                                 // reset so the object can be reused
        height(root);
        return best;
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
       Example 1:      1
                      / \
                     2   3
                    / \
                   4   5
    */
    TreeNode* root = new TreeNode(1);
    root->left = new TreeNode(2);
    root->right = new TreeNode(3);
    root->left->left = new TreeNode(4);
    root->left->right = new TreeNode(5);
    cout << "Example 1: " << sol.diameterOfBinaryTree(root) << "\n";   // 3
    freeTree(root);

    // Example 2: [1,2]
    TreeNode* r2 = new TreeNode(1);
    r2->left = new TreeNode(2);
    cout << "Example 2: " << sol.diameterOfBinaryTree(r2) << "\n";     // 1
    freeTree(r2);

    /*
       Example 3 (longest path avoids the root):
                1
               /
              2
             / \
            3   4
           /     \
          5       6
    */
    TreeNode* r3 = new TreeNode(1);
    r3->left = new TreeNode(2);
    r3->left->left = new TreeNode(3);
    r3->left->right = new TreeNode(4);
    r3->left->left->left = new TreeNode(5);
    r3->left->right->right = new TreeNode(6);
    cout << "Example 3: " << sol.diameterOfBinaryTree(r3) << "\n";     // 4
    freeTree(r3);
    return 0;
}
