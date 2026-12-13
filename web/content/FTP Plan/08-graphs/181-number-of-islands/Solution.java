// #181 Number of islands
// Approach: scan the grid; each unvisited '1' starts a new island, then DFS sinks the whole island.
// Time: O(m*n)   Space: O(m*n) recursion in the worst case
public class Solution {
    static void sink(char[][] g, int r, int c) {
        if (r < 0 || c < 0 || r >= g.length || c >= g[0].length || g[r][c] != '1') return;
        g[r][c] = '0';                    // mark visited by turning land into water
        sink(g, r + 1, c); sink(g, r - 1, c);
        sink(g, r, c + 1); sink(g, r, c - 1);
    }

    static int numIslands(char[][] input) {
        char[][] grid = new char[input.length][];   // copy: caller's grid is untouched
        for (int i = 0; i < input.length; i++) grid[i] = input[i].clone();
        int count = 0;
        for (int r = 0; r < grid.length; r++)
            for (int c = 0; c < grid[0].length; c++)
                if (grid[r][c] == '1') { count++; sink(grid, r, c); }
        return count;
    }

    public static void main(String[] args) {
        char[][] g1 = {
            {'1', '1', '0', '0', '0'},
            {'1', '1', '0', '0', '0'},
            {'0', '0', '1', '0', '0'},
            {'0', '0', '0', '1', '1'}};
        char[][] g2 = {
            {'1', '1', '1', '1', '0'},
            {'1', '1', '0', '1', '0'},
            {'1', '1', '0', '0', '0'},
            {'0', '0', '0', '0', '0'}};
        System.out.println("expected 3 vs got " + numIslands(g1));
        System.out.println("expected 1 vs got " + numIslands(g2));
    }
}
