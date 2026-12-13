// #104 LRU Cache with deque + hashmap
// Approach: a doubly linked list keeps keys in recency order, most recent at the front
//           (head side). A hashmap maps key -> list node, so we can find a node and move it
//           to the front in O(1). On overflow, evict the list's last node (LRU).
// Time    : O(1) average for get and put
// Space   : O(capacity)
import java.util.HashMap;
import java.util.Map;

public class Solution {
    static class LRUCache {
        private static final class Node {
            int key, value;
            Node prev, next;
            Node(int key, int value) { this.key = key; this.value = value; }
        }

        private final int cap;
        private final Map<Integer, Node> mp = new HashMap<>();   // key -> node in the list
        private final Node head = new Node(0, 0);                // sentinel: head.next = most recent
        private final Node tail = new Node(0, 0);                // sentinel: tail.prev = least recent

        LRUCache(int capacity) {
            cap = capacity;
            head.next = tail;
            tail.prev = head;
        }

        private void unlink(Node n) {
            n.prev.next = n.next;
            n.next.prev = n.prev;
        }

        private void pushFront(Node n) {
            n.next = head.next;
            n.prev = head;
            head.next.prev = n;
            head.next = n;
        }

        // move the existing node to the front without reallocating it
        private void touch(Node n) {
            unlink(n);
            pushFront(n);
        }

        int get(int key) {
            Node n = mp.get(key);
            if (n == null) return -1;
            touch(n);
            return n.value;
        }

        void put(int key, int value) {
            Node n = mp.get(key);
            if (n != null) {            // update + mark as recent
                n.value = value;
                touch(n);
                return;
            }
            if (mp.size() == cap) {     // evict least recently used (list back)
                Node lru = tail.prev;
                unlink(lru);
                mp.remove(lru.key);
            }
            n = new Node(key, value);
            pushFront(n);
            mp.put(key, n);
        }
    }

    public static void main(String[] args) {
        LRUCache c = new LRUCache(2);
        c.put(1, 1);
        c.put(2, 2);
        System.out.println("get(1): expected 1 vs got " + c.get(1));
        c.put(3, 3);   // evicts key 2
        System.out.println("get(2): expected -1 vs got " + c.get(2));
        c.put(4, 4);   // evicts key 1
        System.out.println("get(1): expected -1 vs got " + c.get(1));
        System.out.println("get(3): expected 3 vs got " + c.get(3));
        System.out.println("get(4): expected 4 vs got " + c.get(4));
    }
}
