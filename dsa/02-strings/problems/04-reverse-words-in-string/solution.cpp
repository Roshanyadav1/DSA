// Problem : Reverse Words in a String (LeetCode 151)
// Approach: In place — reverse whole string, then copy each word forward (compacting spaces)
//           and reverse it back. Also shown: simple stringstream split version.
// Time    : O(n)
// Space   : O(1) extra for the in-place version
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    string reverseWords(string s) {
        reverse(s.begin(), s.end());          // words now in final order, letters backwards
        int n = s.size(), w = 0;              // w = write position
        int i = 0;                            // i = read position
        while (i < n) {
            if (s[i] == ' ') { i++; continue; }          // skip spaces
            if (w > 0) s[w++] = ' ';                     // single separator between words
            int start = w;
            while (i < n && s[i] != ' ') s[w++] = s[i++]; // copy the word (w <= i always)
            reverse(s.begin() + start, s.begin() + w);    // fix the word's spelling
        }
        s.resize(w);                          // drop everything after the last word
        return s;
    }

    // Simpler O(n)-space version: split, then join backwards.
    string reverseWordsSplit(const string& s) {
        stringstream ss(s);
        vector<string> words;
        string word;
        while (ss >> word) words.push_back(word);        // >> skips any whitespace
        string res;
        for (int k = (int)words.size() - 1; k >= 0; k--) {
            res += words[k];
            if (k > 0) res += ' ';
        }
        return res;
    }
};

int main() {
    Solution sol;
    vector<pair<string, string>> tests = {
        {"the sky is blue", "blue is sky the"},
        {"  hello world  ", "world hello"},
        {"a good   example", "example good a"},
        {"  hi ", "hi"},
    };
    for (auto& [s, expected] : tests)
        cout << '"' << sol.reverseWords(s) << "\" | split: \"" << sol.reverseWordsSplit(s)
             << "\"  expected \"" << expected << "\"\n";
    return 0;
}
