// #105 Implement LFU Cache
// Approach: key -> {value, freq}; freq -> ordered set of keys (LinkedHashSet: oldest first,
//           most recent last, O(1) remove/append - plays the role of the C++ std::list + iterator).
//           Track minFreq. On access, move the key from bucket[f] to bucket[f+1]; if bucket[minFreq]
//           became empty, minFreq++. On overflow, evict the OLDEST key of bucket[minFreq] (least recent
//           among the least frequent). A brand-new key always resets minFreq to 1.
// Time    : O(1) average for get and put
// Space   : O(capacity)
import java.util.HashMap;
import java.util.LinkedHashSet;
import java.util.Map;

public class Solution {
    static class LFUCache {
        private static final class Node {
            int val, freq;
            Node(int val, int freq) { this.val = val; this.freq = freq; }
        }

        private final int cap;
        private int minFreq = 0;
        private final Map<Integer, Node> keys = new HashMap<>();                    // key -> node info
        private final Map<Integer, LinkedHashSet<Integer>> buckets = new HashMap<>(); // freq -> keys, most recent last

        LFUCache(int capacity) { cap = capacity; }

        private void bump(int key) {
            Node nd = keys.get(key);
            LinkedHashSet<Integer> old = buckets.get(nd.freq);
            old.remove(key);                                   // leave old frequency bucket
            if (old.isEmpty()) {
                buckets.remove(nd.freq);
                if (minFreq == nd.freq) minFreq++;             // it was the only min-freq key
            }
            nd.freq++;
            buckets.computeIfAbsent(nd.freq, f -> new LinkedHashSet<>()).add(key);
        }

        int get(int key) {
            if (!keys.containsKey(key)) return -1;
            bump(key);
            return keys.get(key).val;
        }

        void put(int key, int value) {
            if (cap == 0) return;
            if (keys.containsKey(key)) {
                keys.get(key).val = value;
                bump(key);
                return;
            }
            if (keys.size() == cap) {
                LinkedHashSet<Integer> b = buckets.get(minFreq);
                int victim = b.iterator().next();              // LRU among least frequent (oldest entry)
                b.remove(victim);
                if (b.isEmpty()) buckets.remove(minFreq);
                keys.remove(victim);
            }
            minFreq = 1;                                       // new key has freq 1
            buckets.computeIfAbsent(1, f -> new LinkedHashSet<>()).add(key);
            keys.put(key, new Node(value, 1));
        }
    }

    public static void main(String[] args) {
        LFUCache c = new LFUCache(2);
        c.put(1, 1);
        c.put(2, 2);
        System.out.println("get(1): expected 1 vs got " + c.get(1));    // f1=2
        c.put(3, 3);                                                     // evicts 2 (freq 1)
        System.out.println("get(2): expected -1 vs got " + c.get(2));
        System.out.println("get(3): expected 3 vs got " + c.get(3));    // f3=2
        c.put(4, 4);                                                     // tie f=2: evicts LRU key 1
        System.out.println("get(1): expected -1 vs got " + c.get(1));
        System.out.println("get(3): expected 3 vs got " + c.get(3));
        System.out.println("get(4): expected 4 vs got " + c.get(4));
    }
}
