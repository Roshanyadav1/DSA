// #23 Union and Intersection of arrays
// Approach: Two-pointer merge over two sorted arrays; skip duplicates by comparing with back().
// Time    : O(n + m)
// Space   : O(1) extra (besides output)
#include <bits/stdc++.h>
using namespace std;

// append x only if it differs from the last value (keeps the result distinct)
void push(vector<int>& v, int x) {
    if (v.empty() || v.back() != x) v.push_back(x);
}

pair<vector<int>, vector<int>> unionIntersection(const vector<int>& a, const vector<int>& b) {
    vector<int> uni, inter;
    size_t i = 0, j = 0;
    while (i < a.size() && j < b.size()) {
        if (a[i] < b[j]) push(uni, a[i++]);       // a[i] can't appear later in b
        else if (a[i] > b[j]) push(uni, b[j++]);
        else {                                    // common value
            push(uni, a[i]);
            push(inter, a[i]);
            i++, j++;
        }
    }
    while (i < a.size()) push(uni, a[i++]);
    while (j < b.size()) push(uni, b[j++]);
    return {uni, inter};
}

string str(const vector<int>& v) {
    string s = "[";
    for (size_t i = 0; i < v.size(); i++) s += to_string(v[i]) + (i + 1 < v.size() ? "," : "");
    return s + "]";
}

int main() {
    auto [u, in] = unionIntersection({1, 1, 2, 3, 4, 5}, {2, 3, 3, 5, 6});
    cout << "union: expected [1,2,3,4,5,6] vs got " << str(u) << '\n';
    cout << "intersection: expected [2,3,5] vs got " << str(in) << '\n';

    auto [u2, in2] = unionIntersection({2, 2, 2}, {});
    cout << "union: expected [2] vs got " << str(u2) << '\n';
    cout << "intersection: expected [] vs got " << str(in2) << '\n';
}
