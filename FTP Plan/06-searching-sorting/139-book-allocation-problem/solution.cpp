// #139 Book allocation problem
// Approach: binary search the page cap in [max(arr), sum(arr)]. For a cap, greedily count how
//           many students are needed (contiguous blocks). Find the smallest cap needing <= k.
// Time: O(n log(sum))   Space: O(1)
#include <bits/stdc++.h>
using namespace std;

int studentsNeeded(const vector<int>& arr, long long cap) {
    int students = 1;
    long long pages = 0;
    for (int b : arr) {
        if (pages + b > cap) {   // this book doesn't fit: give it to a new student
            students++;
            pages = b;
        } else {
            pages += b;
        }
    }
    return students;
}

long long allocateBooks(const vector<int>& arr, int k) {
    if (k > (int)arr.size()) return -1;   // someone would get no book
    long long lo = *max_element(arr.begin(), arr.end());
    long long hi = accumulate(arr.begin(), arr.end(), 0LL);
    long long ans = hi;
    while (lo <= hi) {
        long long mid = lo + (hi - lo) / 2;
        if (studentsNeeded(arr, mid) <= k) {
            ans = mid;        // feasible: try a smaller cap
            hi = mid - 1;
        } else {
            lo = mid + 1;     // cap too small: needs too many students
        }
    }
    return ans;
}

int main() {
    cout << "[12,34,67,90] k=2: expected 113 vs got " << allocateBooks({12, 34, 67, 90}, 2) << "\n";
    cout << "[15,17,20] k=5:    expected -1 vs got " << allocateBooks({15, 17, 20}, 5) << "\n";
    cout << "[15,17,20] k=2:    expected 32 vs got " << allocateBooks({15, 17, 20}, 2) << "\n";
    return 0;
}
