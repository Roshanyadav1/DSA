// #173 Convert BST to doubly linked list
// Approach: inorder DFS with a 'prev' pointer; link prev <-> cur at each visit.
//           left = prev, right = next. The first visited node is the head.
// Time: O(n)   Space: O(h) recursion (in-place, no new nodes)
#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

const int N = INT_MIN;  // marks a missing child in level-order input

TreeNode* build(const vector<int>& a) {
    if (a.empty() || a[0] == N) return nullptr;
    TreeNode* root = new TreeNode(a[0]);
    queue<TreeNode*> q;
    q.push(root);
    size_t i = 1;
    while (!q.empty() && i < a.size()) {
        TreeNode* cur = q.front(); q.pop();
        if (i < a.size() && a[i] != N) { cur->left = new TreeNode(a[i]); q.push(cur->left); }
        i++;
        if (i < a.size() && a[i] != N) { cur->right = new TreeNode(a[i]); q.push(cur->right); }
        i++;
    }
    return root;
}

class Solution {
    TreeNode* prev = nullptr;   // last node already in the list
    TreeNode* head = nullptr;
    void inorder(TreeNode* cur) {
        if (!cur) return;
        inorder(cur->left);
        if (!prev) head = cur;          // first (smallest) node
        else {
            prev->right = cur;          // prev's right subtree is already finished
            cur->left = prev;           // cur's left subtree is already finished
        }
        prev = cur;
        inorder(cur->right);            // cur->right is rewired only after this call starts
    }
public:
    TreeNode* bstToDll(TreeNode* root) {
        prev = head = nullptr;
        inorder(root);
        return head;
    }
};

int main() {
    /*
            10
           /  \
          5    20
         / \     \
        3   7     30
    */
    Solution s;
    TreeNode* head = s.bstToDll(build({10, 5, 20, 3, 7, N, 30}));
    string fwd, bwd;
    TreeNode* tail = nullptr;
    for (TreeNode* p = head; p; p = p->right) { fwd += to_string(p->val) + " "; tail = p; }
    for (TreeNode* p = tail; p; p = p->left) bwd += to_string(p->val) + " ";   // checks prev links
    cout << "forward:  expected 3 5 7 10 20 30  vs got " << fwd << "\n";
    cout << "backward: expected 30 20 10 7 5 3  vs got " << bwd << "\n";
    cout << "empty: expected null vs got " << (s.bstToDll(nullptr) ? "non-null" : "null") << "\n";
    return 0;
}
