// #229 Longest Word with Prefixes
// Approach: Insert all words into a trie, then DFS from the root stepping only into children
//           that end a word (so every prefix exists). Children are visited a->z and best is
//           replaced only on a strictly longer path -> lexicographically smallest on ties.
// Time    : O(total characters)
// Space   : O(total characters * 26)
#include <bits/stdc++.h>
using namespace std;

struct Node {
    unique_ptr<Node> child[26];
    bool isEnd = false;
};

void dfs(const Node* n, string& path, string& best) {
    if (path.size() > best.size()) best = path;      // strictly longer only (keeps smallest)
    for (int c = 0; c < 26; c++) {
        const Node* nx = n->child[c].get();
        if (!nx || !nx->isEnd) continue;            // prefix must itself be a word
        path.push_back(char('a' + c));
        dfs(nx, path, best);
        path.pop_back();
    }
}

string longestWord(const vector<string>& words) {
    Node root;
    for (const string& w : words) {
        Node* cur = &root;
        for (char ch : w) {
            auto& nx = cur->child[ch - 'a'];
            if (!nx) nx = make_unique<Node>();
            cur = nx.get();
        }
        cur->isEnd = true;
    }
    string path, best;
    dfs(&root, path, best);
    return best;
}

int main() {
    vector<pair<vector<string>, string>> tests = {
        {{"a", "banana", "app", "appl", "ap", "apply", "apple"}, "apple"},
        {{"w", "wo", "wor", "worl", "world"}, "world"},
        {{"abc", "bc"}, ""},
    };
    for (auto& [words, exp] : tests)
        cout << "expected \"" << exp << "\" vs got \"" << longestWord(words) << "\"\n";
    return 0;
}
