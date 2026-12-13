// #241 Implement Disjoint Set Union (DSU)
// Approach: Forest of parent pointers. find() uses path compression (iterative, no deep
//           recursion); unite() uses union by size. A component counter is kept in O(1).
// Time    : O(alpha(n)) amortised per operation (practically constant)
// Space   : O(n)
public class Solution {
    static class DSU {
        private final int[] parent, sz;
        private int count;

        DSU(int n) {
            parent = new int[n];
            sz = new int[n];
            count = n;
            for (int i = 0; i < n; i++) { parent[i] = i; sz[i] = 1; }
        }

        public int find(int x) {
            int root = x;
            while (parent[root] != root) root = parent[root];   // 1) locate the root
            while (parent[x] != root) {                         // 2) path compression
                int next = parent[x];
                parent[x] = root;
                x = next;
            }
            return root;
        }

        public boolean unite(int a, int b) {
            int ra = find(a), rb = find(b);
            if (ra == rb) return false;              // already in the same set (cycle edge)
            if (sz[ra] < sz[rb]) { int t = ra; ra = rb; rb = t; }   // union by size: small under big
            parent[rb] = ra;
            sz[ra] += sz[rb];
            count--;
            return true;
        }

        public boolean connected(int a, int b) { return find(a) == find(b); }

        public int components() { return count; }
    }

    public static void main(String[] args) {
        DSU d = new DSU(5);
        System.out.println("unite(0,1):     expected true  vs got " + d.unite(0, 1));
        System.out.println("unite(2,3):     expected true  vs got " + d.unite(2, 3));
        System.out.println("connected(0,1): expected true  vs got " + d.connected(0, 1));
        System.out.println("connected(1,2): expected false vs got " + d.connected(1, 2));
        System.out.println("unite(1,3):     expected true  vs got " + d.unite(1, 3));
        System.out.println("connected(0,2): expected true  vs got " + d.connected(0, 2));
        System.out.println("unite(0,3):     expected false vs got " + d.unite(0, 3));
        System.out.println("components():   expected 2     vs got " + d.components());
    }
}
