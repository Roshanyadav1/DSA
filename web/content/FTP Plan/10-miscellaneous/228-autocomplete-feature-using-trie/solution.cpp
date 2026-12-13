// #228 Autocomplete Feature using Trie
// Approach: Build a trie of all products. Walk it along the typed word; for every prefix node,
//           DFS its subtree in a->z order and collect the first 3 complete words (they are the
//           lexicographically smallest).
// Time    : O(total chars) build + O(L + DFS until 3 words) per prefix
// Space   : O(total chars * 26)
#include <bits/stdc++.h>
using namespace std;

class Autocomplete {
    struct Node {
        unique_ptr<Node> child[26];      // unique_ptr frees the tree automatically
        bool isEnd = false;
    };
    Node root;

    // DFS in alphabetical order; stop as soon as k words are collected
    void collect(const Node* n, string& path, vector<string>& out, size_t k) const {
        if (out.size() == k) return;
        if (n->isEnd) out.push_back(path);
        for (int c = 0; c < 26 && out.size() < k; c++) {
            if (!n->child[c]) continue;
            path.push_back(char('a' + c));
            collect(n->child[c].get(), path, out, k);
            path.pop_back();
        }
    }

public:
    void insert(const string& w) {
        Node* cur = &root;
        for (char ch : w) {
            auto& nxt = cur->child[ch - 'a'];
            if (!nxt) nxt = make_unique<Node>();
            cur = nxt.get();
        }
        cur->isEnd = true;
    }

    vector<vector<string>> suggest(const string& typed, size_t k = 3) const {
        vector<vector<string>> res;
        const Node* cur = &root;
        string prefix;
        for (char ch : typed) {
            prefix.push_back(ch);
            if (cur) cur = cur->child[ch - 'a'].get();   // once null, stays null
            vector<string> out;
            if (cur) {
                string path = prefix;
                collect(cur, path, out, k);
            }
            res.push_back(out);
        }
        return res;
    }
};

string show(const vector<string>& v) {
    string s = "[";
    for (size_t i = 0; i < v.size(); i++) s += (i ? "," : "") + v[i];
    return s + "]";
}

int main() {
    Autocomplete ac;
    for (string w : {"mobile", "mouse", "moneypot", "monitor", "mousepad"}) ac.insert(w);
    vector<string> expected = {"[mobile,moneypot,monitor]", "[mobile,moneypot,monitor]",
                               "[mouse,mousepad]", "[mouse,mousepad]", "[mouse,mousepad]"};
    auto got = ac.suggest("mouse");
    for (size_t i = 0; i < got.size(); i++)
        cout << "prefix " << string("mouse").substr(0, i + 1) << ": expected " << expected[i]
             << " vs got " << show(got[i]) << "\n";

    Autocomplete ac2;
    ac2.insert("havana");
    auto g2 = ac2.suggest("tat");
    cout << "prefix t (no match): expected [] vs got " << show(g2[0]) << "\n";
    return 0;
}
