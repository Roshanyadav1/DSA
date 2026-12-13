// #147 Find pair with difference k
// Approach: sort, then two pointers moving in the same direction. Too small a difference ->
//           advance j; too large -> advance i. Guard i != j so k = 0 needs a real duplicate.
// Time: O(n log n)   Space: O(1) extra
#include <bits/stdc++.h>
using namespace std;

bool findPair(vector<int> arr, int k) {
    k = abs(k);
    sort(arr.begin(), arr.end());
    int n = arr.size(), i = 0, j = 1;
    while (j < n) {
        if (i == j) { j++; continue; }           // never pair an element with itself
        long long d = (long long)arr[j] - arr[i];
        if (d == k) return true;
        if (d < k) j++;                          // need a bigger difference
        else i++;                                // need a smaller difference
    }
    return false;
}

int main() {
    cout << boolalpha;
    cout << "[5,20,3,2,50,80] k=78: expected true vs got " << findPair({5, 20, 3, 2, 50, 80}, 78) << "\n";
    cout << "[90,70,20,80,50] k=45: expected false vs got " << findPair({90, 70, 20, 80, 50}, 45) << "\n";
    cout << "[1,2,3] k=0:           expected false vs got " << findPair({1, 2, 3}, 0) << "\n";
    cout << "[4,1,4] k=0:           expected true vs got " << findPair({4, 1, 4}, 0) << "\n";
    return 0;
}
