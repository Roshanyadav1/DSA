// #226 Implement HashMap
// Approach: Separate chaining. An array of M buckets, each a linked list of (key, value) entries.
//           hash(key) = key mod M picks the bucket; put/get/remove scan only that bucket.
//           Resizes (doubles buckets, rehashes) when the load factor exceeds 0.75.
// Time    : O(1) average per operation (O(n) worst case if everything collides)
// Space   : O(M + n)
import java.util.LinkedList;

public class Solution {
    static class MyHashMap {
        private static final class Entry {
            final int key;
            int value;
            Entry(int key, int value) { this.key = key; this.value = value; }
        }

        private LinkedList<Entry>[] buckets;
        private int count = 0;

        MyHashMap() { this(10007); }

        MyHashMap(int m) { buckets = newTable(m); }

        @SuppressWarnings({"unchecked", "rawtypes"})
        private static LinkedList<Entry>[] newTable(int m) {
            LinkedList<Entry>[] t = (LinkedList<Entry>[]) new LinkedList[m];
            for (int i = 0; i < m; i++) t[i] = new LinkedList<>();
            return t;
        }

        private int idx(int key) {
            long m = buckets.length;
            return (int) (((key % m) + m) % m);          // safe for negative keys too
        }

        private void rehash() {
            LinkedList<Entry>[] old = buckets;
            buckets = newTable(old.length * 2 + 1);       // grow (odd size spreads keys better)
            for (LinkedList<Entry> b : old)
                for (Entry e : b) buckets[idx(e.key)].add(e);
        }

        public void put(int key, int value) {
            LinkedList<Entry> b = buckets[idx(key)];
            for (Entry e : b) {
                if (e.key == key) { e.value = value; return; }   // overwrite existing key
            }
            b.add(new Entry(key, value));
            if ((long) ++count * 4 > (long) buckets.length * 3) rehash();   // load factor > 0.75
        }

        public int get(int key) {
            for (Entry e : buckets[idx(key)])
                if (e.key == key) return e.value;
            return -1;
        }

        public void remove(int key) {
            var it = buckets[idx(key)].iterator();
            while (it.hasNext()) {
                if (it.next().key == key) { it.remove(); --count; return; }
            }
        }
    }

    public static void main(String[] args) {
        MyHashMap mp = new MyHashMap();
        mp.put(1, 1);
        mp.put(2, 2);
        System.out.println("get(1):  expected 1  vs got " + mp.get(1));
        System.out.println("get(3):  expected -1 vs got " + mp.get(3));
        mp.put(2, 1);
        System.out.println("get(2):  expected 1  vs got " + mp.get(2));
        mp.remove(2);
        System.out.println("get(2):  expected -1 vs got " + mp.get(2));

        // Collisions and resizing with a tiny table
        MyHashMap small = new MyHashMap(3);
        for (int k = 0; k < 50; k++) small.put(k, k * 10);
        small.put(-7, 99);
        System.out.println("get(42): expected 420 vs got " + small.get(42));
        System.out.println("get(-7): expected 99  vs got " + small.get(-7));
    }
}
