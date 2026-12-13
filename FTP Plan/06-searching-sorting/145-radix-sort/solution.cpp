// #145 Radix sort
// Approach: LSD radix sort. For each decimal digit (ones, tens, ...), run a stable counting
//           sort on that digit. Stability preserves the order established by earlier digits.
// Time: O(d * (n + 10))   Space: O(n + 10)   (non-negative integers)
#include <bits/stdc++.h>
using namespace std;

void countingSortByDigit(vector<int>& a, int exp) {
    vector<int> out(a.size());
    int count[10] = {0};
    for (int x : a) count[(x / exp) % 10]++;
    for (int d = 1; d < 10; d++) count[d] += count[d - 1];   // positions end here
    for (int i = (int)a.size() - 1; i >= 0; i--) {           // right-to-left keeps it stable
        int d = (a[i] / exp) % 10;
        out[--count[d]] = a[i];
    }
    a = out;
}

void radixSort(vector<int>& a) {
    if (a.empty()) return;
    int mx = *max_element(a.begin(), a.end());
    for (long long exp = 1; mx / exp > 0; exp *= 10)          // long long: exp*10 can't overflow
        countingSortByDigit(a, (int)exp);
}

string toStr(const vector<int>& v) {
    string s = "[";
    for (size_t i = 0; i < v.size(); i++) s += to_string(v[i]) + (i + 1 < v.size() ? "," : "");
    return s + "]";
}

int main() {
    vector<int> a = {170, 45, 75, 90, 802, 24, 2, 66};
    radixSort(a);
    cout << "expected [2,24,45,66,75,90,170,802] vs got " << toStr(a) << "\n";

    vector<int> b = {0, 0, 0};
    radixSort(b);
    cout << "expected [0,0,0] vs got " << toStr(b) << "\n";
    return 0;
}
