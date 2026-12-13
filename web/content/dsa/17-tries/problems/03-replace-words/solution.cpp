/*
 * Problem : Replace Words (LeetCode 648)
 * Approach: Trie of roots. For each word in the sentence, walk the trie and stop at the
 *           first end-of-word node -> that is the shortest root prefix.
 * Time    : O(D + S)  D = total chars in dictionary, S = sentence length
 * Space   : O(26 * D) for the trie + O(S) output
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
    struct Node {
        Node* child[26] = {};
        bool isEnd = false;                       // a root ends here
    };

    void destroy(Node* node) {
        if (!node) return;
        for (Node* ch : node->child) destroy(ch);
        delete node;
    }

    // Shortest root that prefixes w, or w itself if none.
    string shortestRoot(Node* root, const string& w) {
        Node* cur = root;
        for (int i = 0; i < (int)w.size(); i++) {
            cur = cur->child[w[i] - 'a'];
            if (!cur) return w;                   // path broke: no root matches
            if (cur->isEnd) return w.substr(0, i + 1); // first end = shortest root
        }
        return w;                                 // word is a proper prefix of some root
    }

public:
    string replaceWords(vector<string>& dictionary, string sentence) {
        Node* root = new Node();
        for (const string& r : dictionary) {      // build trie of roots
            Node* cur = root;
            for (char ch : r) {
                int c = ch - 'a';
                if (!cur->child[c]) cur->child[c] = new Node();
                cur = cur->child[c];
            }
            cur->isEnd = true;
        }

        istringstream in(sentence);
        string word, result;
        while (in >> word) {                      // split on spaces
            if (!result.empty()) result += ' ';
            result += shortestRoot(root, word);
        }
        destroy(root);
        return result;
    }
};

int main() {
    Solution s;
    struct Test { vector<string> dict; string sentence, expected; };
    vector<Test> tests = {
        {{"cat", "bat", "rat"}, "the cattle was rattled by the battery", "the cat was rat by the bat"},
        {{"a", "b", "c"}, "aadsfasf absbs bbab cadsfafs", "a a b c"},
        {{"ca", "cat"}, "cattle cab dog", "ca ca dog"},
    };
    for (auto& t : tests) {
        string got = s.replaceWords(t.dict, t.sentence);
        cout << "\"" << t.sentence << "\"\n  -> \"" << got << "\"\n  expected \""
             << t.expected << "\" " << (got == t.expected ? "[OK]" : "[MISMATCH]") << "\n";
    }
    return 0;
}
