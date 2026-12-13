// #227 Implement Trie (Prefix Tree)
// Approach: Each node holds 26 child pointers and an isEnd flag. insert creates missing nodes;
//           search and startsWith share a walk() helper (search also needs isEnd).
// Time    : O(L) per operation (L = word/prefix length)
// Space   : O(total inserted characters * 26)
#include <bits/stdc++.h>
using namespace std;

class Trie {
    struct Node {
        Node* child[26] = {};      // nullptr = no edge for that letter
        bool isEnd = false;        // a word ends exactly here
    };
    Node* root;

    Node* walk(const string& s) const {
        Node* cur = root;
        for (char c : s) {
            cur = cur->child[c - 'a'];
            if (!cur) return nullptr;              // path breaks -> no such prefix
        }
        return cur;
    }
    static void destroy(Node* n) {
        if (!n) return;
        for (Node* c : n->child) destroy(c);
        delete n;
    }

public:
    Trie() : root(new Node()) {}
    ~Trie() { destroy(root); }
    Trie(const Trie&) = delete;                    // owns raw pointers: forbid copies
    Trie& operator=(const Trie&) = delete;

    void insert(const string& word) {
        Node* cur = root;
        for (char c : word) {
            int i = c - 'a';
            if (!cur->child[i]) cur->child[i] = new Node();   // create missing edge
            cur = cur->child[i];
        }
        cur->isEnd = true;
    }
    bool search(const string& word) const {
        Node* n = walk(word);
        return n && n->isEnd;                      // path exists AND a word ends here
    }
    bool startsWith(const string& prefix) const { return walk(prefix) != nullptr; }
};

int main() {
    auto b = [](bool v) { return v ? "true" : "false"; };
    Trie t;
    t.insert("apple");
    cout << "search(apple):    expected true  vs got " << b(t.search("apple")) << "\n";
    cout << "search(app):      expected false vs got " << b(t.search("app")) << "\n";
    cout << "startsWith(app):  expected true  vs got " << b(t.startsWith("app")) << "\n";
    t.insert("app");
    cout << "search(app):      expected true  vs got " << b(t.search("app")) << "\n";
    cout << "startsWith(b):    expected false vs got " << b(t.startsWith("b")) << "\n";
    return 0;
}
