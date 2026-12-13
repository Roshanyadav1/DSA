// #185 Graph representation (adj list, matrix)
// Approach: build an adjacency matrix (O(V^2) memory, O(1) edge check) and an adjacency list
//           (O(V+E) memory, fast neighbour iteration) from the same undirected edge list.
// Time: O(V^2 + E) matrix, O(V + E) list   Space: same
import java.util.*;
import java.util.stream.*;

public class Solution {
    static int[][] buildMatrix(int V, int[][] edges) {
        int[][] mat = new int[V][V];
        for (int[] e : edges) mat[e[0]][e[1]] = mat[e[1]][e[0]] = 1;   // undirected: both directions
        return mat;
    }

    static List<List<Integer>> buildList(int V, int[][] edges) {
        List<List<Integer>> adj = new ArrayList<>();
        for (int i = 0; i < V; i++) adj.add(new ArrayList<>());
        for (int[] e : edges) { adj.get(e[0]).add(e[1]); adj.get(e[1]).add(e[0]); }
        return adj;
    }

    static String rowStr(List<Integer> r) {
        return r.stream().map(String::valueOf).collect(Collectors.joining(" "));
    }

    static String rowStr(int[] r) {
        return Arrays.stream(r).mapToObj(String::valueOf).collect(Collectors.joining(" "));
    }

    public static void main(String[] args) {
        int V = 4;
        int[][] edges = {{0, 1}, {0, 2}, {1, 2}, {2, 3}};
        List<List<Integer>> adj = buildList(V, edges);
        int[][] mat = buildMatrix(V, edges);

        String[] expList = {"1 2", "0 2", "0 1 3", "2"};
        String[] expMat = {"0 1 1 0", "1 0 1 0", "1 1 0 1", "0 0 1 0"};
        System.out.println("Adjacency list:");
        for (int u = 0; u < V; u++)
            System.out.println("  " + u + ": expected " + expList[u] + " vs got " + rowStr(adj.get(u)));
        System.out.println("Adjacency matrix:");
        for (int u = 0; u < V; u++)
            System.out.println("  row " + u + ": expected " + expMat[u] + " vs got " + rowStr(mat[u]));
    }
}
