// Problem: Insertion Sort
// Approach: Keep arr[0..i-1] sorted; shift larger elements right and insert arr[i] in the hole.
// Time: O(n^2) worst/avg, O(n) best (sorted input)   Space: O(1)   Stable: yes
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    void insertionSort(vector<int>& arr) {
        int n = arr.size();
        for (int i = 1; i < n; i++) {
            int key = arr[i];               // element to insert into the sorted prefix
            int j = i - 1;
            while (j >= 0 && arr[j] > key) {  // strict '>' -> equal elements keep their order
                arr[j + 1] = arr[j];          // shift bigger element one step right
                j--;
            }
            arr[j + 1] = key;               // drop key into the hole
        }
    }
};

static void print(const vector<int>& v) {
    for (size_t i = 0; i < v.size(); i++) cout << v[i] << (i + 1 < v.size() ? " " : "");
    cout << "\n";
}

int main() {
    Solution sol;
    vector<vector<int>> tests = {{12, 11, 13, 5, 6}, {4, 3, 2, 1}, {1, 2, 3}};
    // expected: 5 6 11 12 13 | 1 2 3 4 | 1 2 3
    for (auto& t : tests) {
        sol.insertionSort(t);
        print(t);
    }
    return 0;
}
