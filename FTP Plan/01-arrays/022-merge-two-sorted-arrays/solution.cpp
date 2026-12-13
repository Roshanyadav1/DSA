// #22 Merge two sorted arrays
// Approach: Three pointers filling nums1 from the back, always placing the larger tail element.
// Time    : O(m + n)
// Space   : O(1)
#include <bits/stdc++.h>
using namespace std;

void merge(vector<int>& nums1, int m, const vector<int>& nums2, int n) {
    int i = m - 1, j = n - 1, k = m + n - 1;
    while (j >= 0) {                              // leftover nums1 values are already in place
        if (i >= 0 && nums1[i] > nums2[j]) nums1[k--] = nums1[i--];
        else nums1[k--] = nums2[j--];
    }
}

string str(const vector<int>& v) {
    string s = "[";
    for (size_t i = 0; i < v.size(); i++) s += to_string(v[i]) + (i + 1 < v.size() ? "," : "");
    return s + "]";
}

int main() {
    struct Test { vector<int> a; int m; vector<int> b; int n; vector<int> expected; };
    vector<Test> tests = {
        {{1, 2, 3, 0, 0, 0}, 3, {2, 5, 6}, 3, {1, 2, 2, 3, 5, 6}},
        {{0}, 0, {1}, 1, {1}},
        {{4, 5, 6, 0, 0, 0}, 3, {1, 2, 3}, 3, {1, 2, 3, 4, 5, 6}},
    };
    for (auto& t : tests) {
        merge(t.a, t.m, t.b, t.n);
        cout << "expected " << str(t.expected) << " vs got " << str(t.a) << '\n';
    }
}
