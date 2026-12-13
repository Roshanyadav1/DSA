// #230 Median from Data Stream
// Approach: Two heaps. 'lo' (max-heap) holds the smaller half, 'hi' (min-heap) the larger half.
//           Invariants: max(lo) <= min(hi) and lo.size() == hi.size() or hi.size() + 1.
// Time    : addNum O(log n), findMedian O(1)
// Space   : O(n)
#include <bits/stdc++.h>
using namespace std;

class MedianFinder {
    priority_queue<int> lo;                               // max-heap: smaller half
    priority_queue<int, vector<int>, greater<int>> hi;    // min-heap: larger half
public:
    void addNum(int num) {
        lo.push(num);              // 1) tentatively into the smaller half
        hi.push(lo.top());         // 2) its largest moves up -> ordering invariant holds
        lo.pop();
        if (hi.size() > lo.size()) {   // 3) keep lo the same size or one bigger
            lo.push(hi.top());
            hi.pop();
        }
    }
    double findMedian() const {
        if (lo.size() > hi.size()) return lo.top();                // odd count
        return ((double)lo.top() + (double)hi.top()) / 2.0;        // even: avoid int overflow
    }
};

int main() {
    MedianFinder mf;
    mf.addNum(1);
    mf.addNum(2);
    cout << "after 1,2:      expected 1.5 vs got " << mf.findMedian() << "\n";
    mf.addNum(3);
    cout << "after 1,2,3:    expected 2   vs got " << mf.findMedian() << "\n";
    mf.addNum(-5);
    mf.addNum(10);
    cout << "after +(-5,10): expected 2   vs got " << mf.findMedian() << "\n";
    return 0;
}
