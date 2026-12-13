// #230 Median from Data Stream
// Approach: Two heaps. 'lo' (max-heap) holds the smaller half, 'hi' (min-heap) the larger half.
//           Invariants: max(lo) <= min(hi) and lo.size() == hi.size() or hi.size() + 1.
// Time    : addNum O(log n), findMedian O(1)
// Space   : O(n)
import java.util.Collections;
import java.util.PriorityQueue;

public class Solution {
    static class MedianFinder {
        private final PriorityQueue<Integer> lo = new PriorityQueue<>(Collections.reverseOrder()); // max-heap
        private final PriorityQueue<Integer> hi = new PriorityQueue<>();                           // min-heap

        public void addNum(int num) {
            lo.add(num);               // 1) tentatively into the smaller half
            hi.add(lo.poll());         // 2) its largest moves up -> ordering invariant holds
            if (hi.size() > lo.size()) {   // 3) keep lo the same size or one bigger
                lo.add(hi.poll());
            }
        }

        public double findMedian() {
            if (lo.size() > hi.size()) return lo.peek();                       // odd count
            return ((double) lo.peek() + (double) hi.peek()) / 2.0;            // even: avoid int overflow
        }
    }

    // print like C++ iostream: 2.0 -> "2", 1.5 -> "1.5"
    static String fmt(double d) {
        return d == Math.rint(d) ? String.valueOf((long) d) : String.valueOf(d);
    }

    public static void main(String[] args) {
        MedianFinder mf = new MedianFinder();
        mf.addNum(1);
        mf.addNum(2);
        System.out.println("after 1,2:      expected 1.5 vs got " + fmt(mf.findMedian()));
        mf.addNum(3);
        System.out.println("after 1,2,3:    expected 2   vs got " + fmt(mf.findMedian()));
        mf.addNum(-5);
        mf.addNum(10);
        System.out.println("after +(-5,10): expected 2   vs got " + fmt(mf.findMedian()));
    }
}
