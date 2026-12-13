// #69 Count distinct substrings
// Approach: insert every suffix into a Trie; each newly created node is one new distinct substring.
// Time: O(n^2)   Space: O(n^2) nodes worst case
#include <bits/stdc++.h>
using namespace std;

long long countDistinctSubstrings(const string& s) {
    vector<array<int, 26>> trie(1);       // node pool; node 0 is the root, -1 = no child
    trie[0].fill(-1);
    long long count = 0;
    for (size_t i = 0; i < s.size(); i++) {           // insert suffix s[i..]
        int node = 0;
        for (size_t j = i; j < s.size(); j++) {
            int c = s[j] - 'a';
            if (trie[node][c] == -1) {                // unseen prefix-of-suffix = new substring
                trie[node][c] = (int)trie.size();
                trie.emplace_back();
                trie.back().fill(-1);
                count++;
            }
            node = trie[node][c];
        }
    }
    return count;                                     // add 1 if the empty substring counts
}

int main() {
    vector<pair<string, long long>> tests = {{"ababa", 9}, {"aaa", 3}, {"aba", 5}, {"abcd", 10}};
    for (auto& [s, expected] : tests)
        cout << "\"" << s << "\": expected " << expected << " vs got " << countDistinctSubstrings(s) << "\n";
    return 0;
}
