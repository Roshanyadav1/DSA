// #127 Word Break II (backtracking)
// Approach: choose a dictionary word that is a prefix of s[i..], recurse on the rest,
//           memoize suffix start -> list of sentences.
// Time: O(2^n * n) worst case (output can be exponential)   Space: O(2^n * n) memo, O(n) recursion
#include <bits/stdc++.h>
using namespace std;

class WordBreak {
    string s;
    unordered_set<string> dict;
    size_t maxLen = 0;
    unordered_map<int, vector<string>> memo;

    const vector<string>& solve(int i) {
        auto it = memo.find(i);
        if (it != memo.end()) return it->second;
        vector<string> res;
        if (i == (int)s.size()) {
            res.push_back("");                          // one empty sentence: end of string
        } else {
            for (int j = i + 1; j <= (int)s.size() && j - i <= (int)maxLen; j++) {
                string word = s.substr(i, j - i);
                if (!dict.count(word)) continue;        // prefix must be a dictionary word
                for (const string& rest : solve(j))
                    res.push_back(rest.empty() ? word : word + " " + rest);
            }
        }
        return memo[i] = res;
    }

public:
    vector<string> wordBreak(const string& str, const vector<string>& words) {
        s = str;
        dict = unordered_set<string>(words.begin(), words.end());
        maxLen = 0;
        for (auto& w : words) maxLen = max(maxLen, w.size());
        memo.clear();
        return solve(0);
    }
};

string show(const vector<string>& v) {
    string r = "[";
    for (size_t i = 0; i < v.size(); i++) r += (i ? ", \"" : "\"") + v[i] + "\"";
    return r + "]";
}

int main() {
    WordBreak wb;
    vector<string> d1 = {"cat", "cats", "and", "sand", "dog"};
    vector<string> d2 = {"apple", "pen", "applepen", "pine", "pineapple"};
    cout << "expected [\"cat sand dog\", \"cats and dog\"]\ngot      " << show(wb.wordBreak("catsanddog", d1)) << "\n";
    cout << "expected [\"pine apple pen apple\", \"pine applepen apple\", \"pineapple pen apple\"]\ngot      "
         << show(wb.wordBreak("pineapplepenapple", d2)) << "\n";
    cout << "expected []\ngot      " << show(wb.wordBreak("catsandog", d1)) << "\n";
    return 0;
}
