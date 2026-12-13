// #56 Substring with concatenation of all words
// Approach: w sliding windows (one per offset 0..w-1) that move in word-sized chunks, matching counts.
// Time: O(n * w)   Space: O(m * w)
#include <bits/stdc++.h>
using namespace std;

vector<int> findSubstring(const string& s, const vector<string>& words) {
    vector<int> res;
    int n = (int)s.size(), m = (int)words.size(), w = (int)words[0].size();
    if (n < m * w) return res;
    unordered_map<string, int> target;
    for (auto& word : words) target[word]++;

    for (int offset = 0; offset < w; offset++) {          // every possible chunk alignment
        unordered_map<string, int> window;
        int l = offset, count = 0;
        for (int r = offset; r + w <= n; r += w) {
            string word = s.substr(r, w);
            if (!target.count(word)) {                     // not a word: restart after it
                window.clear();
                count = 0;
                l = r + w;
                continue;
            }
            window[word]++;
            count++;
            while (window[word] > target[word]) {          // too many copies: drop from the left
                window[s.substr(l, w)]--;
                count--;
                l += w;
            }
            if (count == m) {                              // window holds exactly all words
                res.push_back(l);
                window[s.substr(l, w)]--;                  // slide one chunk to keep searching
                count--;
                l += w;
            }
        }
    }
    sort(res.begin(), res.end());
    return res;
}

string show(const vector<int>& v) {
    string out = "[";
    for (size_t i = 0; i < v.size(); i++) out += (i ? ", " : "") + to_string(v[i]);
    return out + "]";
}

int main() {
    vector<tuple<string, vector<string>, vector<int>>> tests = {
        {"barfoothefoobarman", {"foo", "bar"}, {0, 9}},
        {"barfoofoobarthefoobarman", {"bar", "foo", "the"}, {6, 9, 12}},
        {"wordgoodgoodgoodbestword", {"word", "good", "best", "word"}, {}}};
    for (auto& [s, words, expected] : tests)
        cout << "\"" << s << "\": expected " << show(expected) << " vs got " << show(findSubstring(s, words)) << "\n";
    return 0;
}
