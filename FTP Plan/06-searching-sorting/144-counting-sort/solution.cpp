// #144 Counting sort
// Approach: count each value (offset by min to allow negatives), prefix-sum the counts so
//           count[v] = #elements <= v, then place elements right-to-left (stable).
// Time: O(n + k)   Space: O(n + k), k = max - min + 1
#include <bits/stdc++.h>
using namespace std;

vector<int> countingSort(const vector<int>& arr) {
    if (arr.empty()) return {};
    int mn = *min_element(arr.begin(), arr.end());
    int mx = *max_element(arr.begin(), arr.end());
    vector<int> count(mx - mn + 1, 0);
    for (int x : arr) count[x - mn]++;                         // frequencies
    for (size_t v = 1; v < count.size(); v++) count[v] += count[v - 1];   // #elements <= v
    vector<int> out(arr.size());
    for (int i = (int)arr.size() - 1; i >= 0; i--)             // right-to-left -> stable
        out[--count[arr[i] - mn]] = arr[i];                    // last slot for this value
    return out;
}

string toStr(const vector<int>& v) {
    string s = "[";
    for (size_t i = 0; i < v.size(); i++) s += to_string(v[i]) + (i + 1 < v.size() ? "," : "");
    return s + "]";
}

int main() {
    cout << "expected [1,2,2,3,3,4,8] vs got " << toStr(countingSort({4, 2, 2, 8, 3, 3, 1})) << "\n";
    cout << "expected [-10,-5,-3,-1,0,5,8,10] vs got "
         << toStr(countingSort({-5, -10, 0, -3, 8, 5, -1, 10})) << "\n";
    return 0;
}
