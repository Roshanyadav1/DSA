// #53 Group Anagrams
// Approach: canonical key = sorted word; hash map key -> list of words.
// Time: O(n * k log k)   Space: O(n * k)
#include <bits/stdc++.h>
using namespace std;

vector<vector<string>> groupAnagrams(const vector<string>& strs) {
    unordered_map<string, vector<string>> groups;
    for (const string& w : strs) {
        string key = w;
        sort(key.begin(), key.end());   // all anagrams share the same sorted form
        groups[key].push_back(w);       // operator[] creates the group if new
    }
    vector<vector<string>> res;
    for (auto& [key, words] : groups) res.push_back(std::move(words));
    return res;
}

// Sort words inside groups and the groups themselves so output is deterministic.
string show(vector<vector<string>> g) {
    for (auto& v : g) sort(v.begin(), v.end());
    sort(g.begin(), g.end());
    string out = "[";
    for (size_t i = 0; i < g.size(); i++) {
        out += (i ? ", [" : "[");
        for (size_t j = 0; j < g[i].size(); j++) out += (j ? "," : "") + g[i][j];
        out += "]";
    }
    return out + "]";
}

int main() {
    vector<string> strs = {"eat", "tea", "tan", "ate", "nat", "bat"};
    vector<vector<string>> expected = {{"eat", "tea", "ate"}, {"tan", "nat"}, {"bat"}};
    cout << "expected " << show(expected) << "\n";
    cout << "got      " << show(groupAnagrams(strs)) << "\n";
    return 0;
}
