/*
 * Problem : Longest Word in Dictionary (LeetCode 720)
 * Approach: Insert all words into a trie (end nodes remember their word).
 *           DFS from the root stepping ONLY into end-of-word children, in a..z order;
 *           keep the first deepest word (strictly longer replaces) -> lexicographically smallest.
 *           Also includes the sort + hash set alternative.
 * Time    : O(26 * total characters)
 * Space   : O(26 * total characters)
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
    struct Node {
        Node* child[26] = {};
        int wordIdx = -1;                         // index into words if a word ends here, else -1
    };
    vector<string>* words_ = nullptr;
    string best;

    void dfs(Node* node) {
        for (int c = 0; c < 26; c++) {            // a..z order -> lexicographic tie-break
            Node* nx = node->child[c];
            if (!nx || nx->wordIdx == -1) continue;   // only walk through complete words
            const string& w = (*words_)[nx->wordIdx];
            if (w.size() > best.size()) best = w;     // strictly longer only
            dfs(nx);
        }
    }

    void destroy(Node* node) {
        if (!node) return;
        for (Node* ch : node->child) destroy(ch);
        delete node;
    }

public:
    // ---------- Trie + DFS ----------
    string longestWord(vector<string>& words) {
        Node* root = new Node();
        for (int i = 0; i < (int)words.size(); i++) {
            Node* cur = root;
            for (char ch : words[i]) {
                int c = ch - 'a';
                if (!cur->child[c]) cur->child[c] = new Node();
                cur = cur->child[c];
            }
            cur->wordIdx = i;                     // mark end of word
        }
        words_ = &words;
        best = "";
        dfs(root);
        destroy(root);
        return best;
    }

    // ---------- Alternative: sort + hash set ----------
    string longestWordSort(vector<string> words) {
        sort(words.begin(), words.end());         // prefixes come before extensions
        unordered_set<string> built = {""};       // empty string is trivially buildable
        string ans;
        for (const string& w : words) {
            if (built.count(w.substr(0, w.size() - 1))) { // w minus last char is buildable
                built.insert(w);
                if (w.size() > ans.size()) ans = w;      // sorted -> first of a length is smallest
            }
        }
        return ans;
    }
};

int main() {
    Solution s;
    vector<pair<vector<string>, string>> tests = {
        {{"w", "wo", "wor", "worl", "world"}, "world"},
        {{"a", "banana", "app", "appl", "ap", "apply", "apple"}, "apple"},
        {{"yo", "ew", "fc", "zrc", "yodn", "fcm", "qm", "qmo", "fcmz", "z", "ypq"}, "z"},
        {{"abc", "bc"}, ""},
    };
    for (auto& [words, expected] : tests) {
        cout << "words = [";
        for (size_t i = 0; i < words.size(); i++) cout << words[i] << (i + 1 < words.size() ? ", " : "");
        cout << "] -> trie: \"" << s.longestWord(words) << "\""
             << " | sort+set: \"" << s.longestWordSort(words) << "\""
             << " | expected: \"" << expected << "\"\n";
    }
    return 0;
}
