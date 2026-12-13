// #188 Floyd-Warshall algorithm
// Approach: DP over allowed intermediate vertices: for k, for i, for j:
//           d[i][j] = min(d[i][j], d[i][k] + d[k][j]). k must be the outer loop.
// Time: O(n^3)   Space: O(1) extra (in place)
public class Solution {
    static void floydWarshall(int[][] d) {
        int n = d.length;
        final int INF = Integer.MAX_VALUE;
        for (int[] row : d) for (int j = 0; j < n; j++) if (row[j] == -1) row[j] = INF;   // -1 means no edge
        for (int k = 0; k < n; k++)
            for (int i = 0; i < n; i++)
                for (int j = 0; j < n; j++)
                    if (d[i][k] != INF && d[k][j] != INF && d[i][k] + d[k][j] < d[i][j])
                        d[i][j] = d[i][k] + d[k][j];   // route i -> k -> j is shorter
        for (int[] row : d) for (int j = 0; j < n; j++) if (row[j] == INF) row[j] = -1;
    }

    static String str(int[][] g) {
        StringBuilder s = new StringBuilder("[");
        for (int i = 0; i < g.length; i++) {
            s.append(i > 0 ? ",[" : "[");
            for (int j = 0; j < g[i].length; j++) s.append(j > 0 ? "," : "").append(g[i][j]);
            s.append("]");
        }
        return s.append("]").toString();
    }

    public static void main(String[] args) {
        int[][] mat = {{0, 3, -1, 7}, {8, 0, 2, -1}, {5, -1, 0, 1}, {2, -1, -1, 0}};
        floydWarshall(mat);
        System.out.println("expected [[0,3,5,6],[5,0,2,3],[3,6,0,1],[2,5,7,0]] vs got " + str(mat));

        int[][] mat2 = {{0, 4}, {-1, 0}};   // no path 1 -> 0
        floydWarshall(mat2);
        System.out.println("expected [[0,4],[-1,0]] vs got " + str(mat2));
    }
}
