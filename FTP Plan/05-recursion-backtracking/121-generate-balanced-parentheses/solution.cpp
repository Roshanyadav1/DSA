// #121 Generate balanced parentheses
// Approach: backtracking that only builds valid prefixes: add '(' while open < n, ')' while close < open.
// Time: O(4^n / sqrt(n)) (Catalan many results x O(n))   Space: O(n) recursion
#include <bits/stdc++.h>
using namespace std;

void dfs(int n, int open, int close, string& cur, vector<string>& out) {
    if ((int)cur.size() == 2 * n) {
        out.push_back(cur);
        return;
    }
    if (open < n) {                         // still have '(' left to use
        cur.push_back('(');
        dfs(n, open + 1, close, cur, out);
        cur.pop_back();
    }
    if (close < open) {                     // only close what has been opened
        cur.push_back(')');
        dfs(n, open, close + 1, cur, out);
        cur.pop_back();
    }
}

vector<string> generateParenthesis(int n) {
    vector<string> out;
    string cur;
    dfs(n, 0, 0, cur, out);
    return out;
}

string join(const vector<string>& v) {
    string r;
    for (size_t i = 0; i < v.size(); i++) r += (i ? " " : "") + v[i];
    return r;
}

int main() {
    cout << "n = 3:\n  expected ((())) (()()) (())() ()(()) ()()()\n  got      " << join(generateParenthesis(3)) << "\n";
    cout << "n = 1: expected () vs got " << join(generateParenthesis(1)) << "\n";
    cout << "n = 8 count: expected 1430 vs got " << generateParenthesis(8).size() << "\n";
    return 0;
}
