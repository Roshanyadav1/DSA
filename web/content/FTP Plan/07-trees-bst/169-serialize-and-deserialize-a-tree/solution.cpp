// #169 Serialize and deserialize a tree
// Approach: preorder with '#' null markers, comma-separated. Null markers make
//           a single traversal unambiguous; deserialize reads tokens in the same order.
// Time: O(n) both ways   Space: O(n) string, O(h) recursion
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

class Codec {
    void ser(TreeNode* n, string& out) {
        if (!n) { out += "#,"; return; }      // marker for a missing child
        out += to_string(n->val) + ",";
        ser(n->left, out);
        ser(n->right, out);
    }
    TreeNode* des(const vector<string>& tok, size_t& i) {
        const string& t = tok[i++];           // consume the next token
        if (t == "#") return nullptr;
        TreeNode* n = new TreeNode(stoi(t));  // stoi handles negatives / multi-digit
        n->left = des(tok, i);                // same order as serialize: left, then right
        n->right = des(tok, i);
        return n;
    }
public:
    string serialize(TreeNode* root) {
        string out;
        ser(root, out);
        return out;
    }
    TreeNode* deserialize(const string& data) {
        vector<string> tok;
        string cur;
        stringstream ss(data);
        while (getline(ss, cur, ',')) tok.push_back(cur);
        size_t i = 0;
        return des(tok, i);
    }
};

int main() {
    Codec c;
    /*
            1
           / \
          2   3
             / \
            4   5
    */
    TreeNode* root = build({1, 2, 3, N, N, 4, 5});
    string s = c.serialize(root);
    cout << "expected 1,2,#,#,3,4,#,#,5,#,#, vs got " << s << "\n";
    string again = c.serialize(c.deserialize(s));            // round trip
    cout << boolalpha << "round trip equal: expected true vs got " << (again == s) << "\n";

    TreeNode* neg = build({-12, N, 345});                    // negative + multi-digit values
    cout << "expected -12,#,345,#,#, vs got " << c.serialize(c.deserialize(c.serialize(neg))) << "\n";
    cout << "empty: expected #, vs got " << c.serialize(c.deserialize("#,")) << "\n";
    return 0;
}
