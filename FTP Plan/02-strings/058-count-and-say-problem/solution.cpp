// #58 Count and Say problem
// Approach: simulate n-1 rounds of run-length encoding using an i/j block scan.
// Time: O(sum of term lengths) ~ O(1.303^n)   Space: O(|term_n|)
#include <bits/stdc++.h>
using namespace std;

string countAndSay(int n) {
    string cur = "1";
    for (int step = 1; step < n; step++) {
        string next;
        int i = 0, len = (int)cur.size();
        while (i < len) {
            int j = i;
            while (j < len && cur[j] == cur[i]) j++;   // j stops at the end of the equal block
            next += to_string(j - i);                  // count first...
            next += cur[i];                            // ...then the digit
            i = j;
        }
        cur = next;
    }
    return cur;
}

int main() {
    vector<pair<int, string>> tests = {{1, "1"}, {2, "11"}, {3, "21"}, {4, "1211"}, {5, "111221"}, {6, "312211"}};
    for (auto& [n, expected] : tests)
        cout << "n=" << n << ": expected \"" << expected << "\" vs got \"" << countAndSay(n) << "\"\n";
    return 0;
}
