// Problem : String Compression (LeetCode 443)
// Approach: Read pointer finds each run [i, j); write pointer writes char + count digits.
// Time    : O(n)
// Space   : O(1) extra
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int compress(vector<char>& chars) {
        int n = chars.size();
        int w = 0;                                   // write position
        int i = 0;                                   // start of current run
        while (i < n) {
            int j = i;
            while (j < n && chars[j] == chars[i]) j++;   // [i, j) is one run
            int len = j - i;
            chars[w++] = chars[i];                   // the character itself
            if (len > 1) {
                for (char d : to_string(len))        // "12" -> '1', '2'
                    chars[w++] = d;                  // safe: compressed run <= original run
            }
            i = j;                                   // jump to the next run
        }
        return w;                                    // new logical length
    }
};

int main() {
    Solution sol;
    vector<pair<string, string>> tests = {
        {"aabbccc", "a2b2c3"},
        {"a", "a"},
        {"abbbbbbbbbbbb", "ab12"},
        {"aabaa", "a2ba2"},
    };
    for (auto& [input, expected] : tests) {
        vector<char> chars(input.begin(), input.end());
        int len = sol.compress(chars);
        cout << input << " -> " << len << " \"" << string(chars.begin(), chars.begin() + len)
             << "\"  expected " << expected.size() << " \"" << expected << "\"\n";
    }
    return 0;
}
