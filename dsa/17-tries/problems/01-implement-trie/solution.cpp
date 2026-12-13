/*
 * Problem : Implement Trie (Prefix Tree) (LeetCode 208)
 * Approach: Each node has 26 child pointers and an isEnd flag.
 *           insert creates missing nodes; search / startsWith share a walk() helper.
 * Time    : O(L) per operation (L = length of word/prefix)
 * Space   : O(total inserted characters * 26)
 */
#include <bits/stdc++.h>
using namespace std;

struct TrieNode {
    TrieNode* child[26] = {};                     // nullptr = no edge for that letter
    bool isEnd = false;                           // true if a word ends at this node
};

class Trie {
public:
    Trie() : root(new TrieNode()) {}
    ~Trie() { destroy(root); }                    // free all nodes
    Trie(const Trie&) = delete;                   // owning raw pointers: forbid copies
    Trie& operator=(const Trie&) = delete;

    void insert(const string& word) {
        TrieNode* cur = root;
        for (char c : word) {
            int i = c - 'a';                      // map 'a'..'z' -> 0..25
            if (!cur->child[i]) cur->child[i] = new TrieNode(); // create missing edge
            cur = cur->child[i];
        }
        cur->isEnd = true;                        // mark the end of the word
    }

    bool search(const string& word) {
        TrieNode* node = walk(word);
        return node != nullptr && node->isEnd;    // path exists AND a word ends here
    }

    bool startsWith(const string& prefix) {
        return walk(prefix) != nullptr;           // path exists is enough
    }

private:
    TrieNode* root;

    // Follow s from the root; return the last node, or nullptr if the path breaks.
    TrieNode* walk(const string& s) {
        TrieNode* cur = root;
        for (char c : s) {
            cur = cur->child[c - 'a'];
            if (!cur) return nullptr;             // no word has this prefix
        }
        return cur;
    }

    void destroy(TrieNode* node) {
        if (!node) return;
        for (TrieNode* ch : node->child) destroy(ch);
        delete node;
    }
};

int main() {
    cout << boolalpha;

    // Example 1 (LeetCode)
    Trie t;
    t.insert("apple");
    cout << "search(\"apple\")     -> " << t.search("apple") << " (expected true)\n";
    cout << "search(\"app\")       -> " << t.search("app") << " (expected false)\n";
    cout << "startsWith(\"app\")   -> " << t.startsWith("app") << " (expected true)\n";
    t.insert("app");
    cout << "search(\"app\")       -> " << t.search("app") << " (expected true)\n";

    // Example 2
    Trie t2;
    t2.insert("bat");
    t2.insert("bad");
    cout << "search(\"ba\")        -> " << t2.search("ba") << " (expected false)\n";
    cout << "startsWith(\"ba\")    -> " << t2.startsWith("ba") << " (expected true)\n";
    cout << "search(\"bad\")       -> " << t2.search("bad") << " (expected true)\n";
    cout << "startsWith(\"c\")     -> " << t2.startsWith("c") << " (expected false)\n";
    return 0;
}
