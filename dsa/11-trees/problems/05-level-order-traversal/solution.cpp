// Problem : Binary Tree Level Order Traversal (LeetCode 102)
// Approach: BFS with a queue; snapshot q.size() at the start of each level.
// Time    : O(n)
// Space   : O(w) queue, w = max width of the tree (O(n) worst case)
#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

class Solution {
public:
    vector<vector<int>> levelOrder(TreeNode* root) {
        vector<vector<int>> res;
        if (!root) return res;                 // never push a null root
        queue<TreeNode*> q;
        q.push(root);
        while (!q.empty()) {
            int sz = q.size();                 // exactly the nodes of the current level
            vector<int> level;
            for (int i = 0; i < sz; i++) {
                TreeNode* node = q.front();
                q.pop();
                level.push_back(node->val);
                if (node->left) q.push(node->left);     // children belong to the next level
                if (node->right) q.push(node->right);
            }
            res.push_back(level);
        }
        return res;
    }
};

void print(const vector<vector<int>>& v) {
    cout << "[";
    for (size_t i = 0; i < v.size(); i++) {
        cout << "[";
        for (size_t j = 0; j < v[i].size(); j++) cout << v[i][j] << (j + 1 < v[i].size() ? "," : "");
        cout << "]" << (i + 1 < v.size() ? "," : "");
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
    print(sol.levelOrder(root));            // [[3],[9,20],[15,7]]
    freeTree(root);

    // Example 2: single node
    TreeNode* single = new TreeNode(1);
    print(sol.levelOrder(single));          // [[1]]
    delete single;

    // Example 3: empty tree
    print(sol.levelOrder(nullptr));         // []
    return 0;
}
