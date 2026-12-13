// Problem : Group Anagrams (LeetCode 49)
// Approach: Canonical key (sorted word, or 26-letter count signature) -> hash map of groups.
// Time    : O(n * k log k) with sorted key, O(n * k) with count key
// Space   : O(n * k)
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<vector<string>> groupAnagrams(vector<string>& strs) {
        unordered_map<string, vector<string>> groups;   // canonical key -> words
        for (const string& s : strs) {
            string key = s;
            sort(key.begin(), key.end());               // all anagrams share the sorted form
            groups[key].push_back(s);                   // operator[] creates the group if new
        }
        vector<vector<string>> res;
        res.reserve(groups.size());
        for (auto& [key, words] : groups)
            res.push_back(std::move(words));                 // move: no copying of the vectors
        return res;
    }

    // O(n * k) alternative: key is the letter-count signature, e.g. "1#0#0#...".
    vector<vector<string>> groupAnagramsCount(vector<string>& strs) {
        unordered_map<string, vector<string>> groups;
        for (const string& s : strs) {
            int cnt[26] = {0};
            for (char c : s) cnt[c - 'a']++;
            string key;
            for (int c : cnt) { key += to_string(c); key += '#'; }  // '#' avoids ambiguity (1,11 vs 11,1)
            groups[key].push_back(s);
        }
        vector<vector<string>> res;
        for (auto& [key, words] : groups) res.push_back(std::move(words));
        return res;
    }
};

// Sort groups (and words inside) so the output is deterministic for printing.
void printGroups(vector<vector<string>> g) {
    for (auto& v : g) sort(v.begin(), v.end());
    sort(g.begin(), g.end());
    cout << '[';
    for (int i = 0; i < (int)g.size(); i++) {
        cout << '[';
        for (int j = 0; j < (int)g[i].size(); j++)
            cout << '"' << g[i][j] << '"' << (j + 1 < (int)g[i].size() ? "," : "");
        cout << ']' << (i + 1 < (int)g.size() ? ", " : "");
    }
    cout << "]\n";
}

int main() {
    Solution sol;
    vector<string> a = {"eat", "tea", "tan", "ate", "nat", "bat"};
    cout << "sorted-key: "; printGroups(sol.groupAnagrams(a));
    cout << "count-key : "; printGroups(sol.groupAnagramsCount(a));
    cout << "expected  : [[\"ate\",\"eat\",\"tea\"], [\"bat\"], [\"nat\",\"tan\"]] (any order)\n";

    vector<string> b = {""};
    cout << "[\"\"] -> "; printGroups(sol.groupAnagrams(b));
    vector<string> c = {"a"};
    cout << "[\"a\"] -> "; printGroups(sol.groupAnagrams(c));
    return 0;
}
