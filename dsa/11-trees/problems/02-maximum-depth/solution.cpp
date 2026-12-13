// Problem : Maximum Depth of Binary Tree (LeetCode 104)
// Approach: Bottom-up recursion: depth(node) = 1 + max(depth(left), depth(right)).
//           Also shows the BFS level-counting alternative.
// Time    : O(n)
// Space   : O(h) recursion (DFS) / O(w) queue (BFS)
#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

class Solution {
public:
    int maxDepth(TreeNode* root) {
        if (!root) return 0;                      // empty subtree contributes 0 nodes
        int L = maxDepth(root->left);             // depth of left subtree
        int R = maxDepth(root->right);            // depth of right subtree
        return 1 + max(L, R);                     // count this node + deeper side
    }

    int maxDepthBFS(TreeNode* root) {
        if (!root) return 0;
        int depth = 0;
        queue<TreeNode*> q;
        q.push(root);
        while (!q.empty()) {
            depth++;                              // entering a new level
            for (int sz = q.size(); sz > 0; sz--) {
                TreeNode* n = q.front(); q.pop();
                if (n->left) q.push(n->left);
                if (n->right) q.push(n->right);
            }
        }
        return depth;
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
       Example 1:      3
                      / \
                     9   20
                        /  \
                       15   7
    */
    TreeNode* root = new TreeNode(3);
    root->left = new TreeNode(9);
    root->right = new TreeNode(20);
    root->right->left = new TreeNode(15);
    root->right->right = new TreeNode(7);
    cout << "Example 1: DFS = " << sol.maxDepth(root) << ", BFS = " << sol.maxDepthBFS(root) << "\n"; // 3, 3
    freeTree(root);

    // Example 2:  1 -> right 2
    TreeNode* r2 = new TreeNode(1);
    r2->right = new TreeNode(2);
    cout << "Example 2: DFS = " << sol.maxDepth(r2) << ", BFS = " << sol.maxDepthBFS(r2) << "\n";     // 2, 2
    freeTree(r2);

    // Example 3: empty
    cout << "Example 3: DFS = " << sol.maxDepth(nullptr) << ", BFS = " << sol.maxDepthBFS(nullptr) << "\n"; // 0, 0
    return 0;
}
