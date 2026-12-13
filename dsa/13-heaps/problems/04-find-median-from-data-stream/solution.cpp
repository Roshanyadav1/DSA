// Problem : Find Median from Data Stream (LeetCode 295)
// Approach: Two heaps. 'lo' (max-heap) stores the smaller half, 'hi' (min-heap) the larger half.
//           Invariants: max(lo) <= min(hi) and lo.size() == hi.size() or hi.size() + 1.
// Time    : addNum O(log n), findMedian O(1)
// Space   : O(n)
#include <bits/stdc++.h>
using namespace std;

class MedianFinder {
    priority_queue<int> lo;                                 // max-heap: smaller half
    priority_queue<int, vector<int>, greater<int>> hi;      // min-heap: larger half
public:
    MedianFinder() {}

    void addNum(int num) {
        lo.push(num);                   // 1) tentatively put it in the smaller half
        hi.push(lo.top());              // 2) largest of the smaller half moves up -> ordering holds
        lo.pop();
        if (hi.size() > lo.size()) {    // 3) keep lo at least as big as hi
            lo.push(hi.top());
            hi.pop();
        }
    }

    double findMedian() {
        if (lo.size() > hi.size()) return lo.top();                // odd count: middle is lo's top
        return ((double)lo.top() + (double)hi.top()) / 2.0;        // even: average of the two middles
    }
};

int main() {
    cout << fixed << setprecision(1);

    // Example 1
    MedianFinder mf;
    mf.addNum(1);
    mf.addNum(2);
    cout << "Example 1: median after [1,2]   = " << mf.findMedian() << "\n";   // 1.5
    mf.addNum(3);
    cout << "Example 1: median after [1,2,3] = " << mf.findMedian() << "\n";   // 2.0

    // Example 2: median after each insertion
    MedianFinder mf2;
    cout << "Example 2:";
    for (int x : {5, 15, 1, 3}) {
        mf2.addNum(x);
        cout << " " << mf2.findMedian();                                      // 5.0 10.0 5.0 4.0
    }
    cout << "\n";
    return 0;
}
