// #90 LRU Cache (linked list + hashmap)
// Approach: a doubly linked list keeps keys in recency order (most recent right after head),
//           and a hash map key -> node gives O(1) lookup. On get/put, move the node to the front;
//           when over capacity, evict the node just before the tail sentinel.
// Time: O(1) per get/put   Space: O(capacity)
import java.util.HashMap;
import java.util.Map;

public class Solution {
    static class LRUCache {
        private static class Node {
            int key, val;
            Node prev, next;
            Node(int k, int v) { key = k; val = v; }
        }

        private final int cap;
        private final Map<Integer, Node> pos = new HashMap<>();   // key -> node in the list
        private final Node head = new Node(0, 0);                 // sentinel: head.next is MOST recently used
        private final Node tail = new Node(0, 0);                 // sentinel: tail.prev is LEAST recently used

        LRUCache(int capacity) {
            cap = capacity;
            head.next = tail;
            tail.prev = head;
        }

        private void unlink(Node n) { n.prev.next = n.next; n.next.prev = n.prev; }

        private void pushFront(Node n) {
            n.next = head.next; n.prev = head;
            head.next.prev = n; head.next = n;
        }

        int get(int key) {
            Node n = pos.get(key);
            if (n == null) return -1;
            unlink(n); pushFront(n);                 // touched -> most recent
            return n.val;
        }

        void put(int key, int value) {
            Node n = pos.get(key);
            if (n != null) {                         // update existing key
                n.val = value;
                unlink(n); pushFront(n);
                return;
            }
            if (pos.size() == cap) {                 // full: evict least recent
                Node lru = tail.prev;
                unlink(lru);
                pos.remove(lru.key);                 // this is why nodes store the key
            }
            n = new Node(key, value);
            pushFront(n);
            pos.put(key, n);
        }
    }

    public static void main(String[] args) {
        LRUCache c = new LRUCache(2);
        c.put(1, 1);
        c.put(2, 2);
        System.out.println("get(1): expected 1 vs got " + c.get(1));     // order now: 1, 2
        c.put(3, 3);                                                      // evicts key 2
        System.out.println("get(2): expected -1 vs got " + c.get(2));
        c.put(4, 4);                                                      // evicts key 1
        System.out.println("get(1): expected -1 vs got " + c.get(1));
        System.out.println("get(3): expected 3 vs got " + c.get(3));
        System.out.println("get(4): expected 4 vs got " + c.get(4));
    }
}
