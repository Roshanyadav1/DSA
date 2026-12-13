// #244 Decode String Problem
// Approach: Stack of saved contexts. On '[' push (string built so far, repeat count) and start
//           fresh; on ']' pop and set cur = prev + cur repeated k times. Digits accumulate.
// Time    : O(output length)
// Space   : O(output length)
#include <bits/stdc++.h>
using namespace std;

string decodeString(const string& s) {
    vector<pair<string, int>> st;          // (outer string, repeat count for inner part)
    string cur;
    int k = 0;
    for (char ch : s) {
        if (isdigit((unsigned char)ch)) {
            k = k * 10 + (ch - '0');        // multi-digit counts like 12[a]
        } else if (ch == '[') {
            st.push_back({cur, k});         // pause the outer level
            cur.clear();
            k = 0;
        } else if (ch == ']') {
            auto [prev, times] = st.back();
            st.pop_back();
            string rep;
            rep.reserve(prev.size() + cur.size() * times);
            rep = prev;
            for (int i = 0; i < times; i++) rep += cur;   // repeat inner part
            cur = std::move(rep);
        } else {
            cur += ch;
        }
    }
    return cur;
}

int main() {
    vector<pair<string, string>> tests = {
        {"3[a]2[bc]", "aaabcbc"},
        {"3[a2[c]]", "accaccacc"},
        {"2[abc]3[cd]ef", "abcabccdcdcdef"},
        {"10[x]", "xxxxxxxxxx"},
    };
    for (auto& [in, exp] : tests)
        cout << in << ": expected " << exp << " vs got " << decodeString(in) << "\n";
    return 0;
}
