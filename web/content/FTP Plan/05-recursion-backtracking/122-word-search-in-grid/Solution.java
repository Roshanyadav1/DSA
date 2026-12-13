// #122 Word search in grid
// Approach: DFS + backtracking from every cell; mark the cell '#' while on the path, restore after.
// Time: O(m * n * 3^L)   Space: O(L) recursion depth
public class Solution {
    static boolean dfs(char[][] b, String w, int r, int c, int k) {
        if (r < 0 || c < 0 || r >= b.length || c >= b[0].length) return false;
        if (b[r][c] != w.charAt(k)) return false;       // mismatch, or '#' = already on the path
        if (k == w.length() - 1) return true;           // matched the last letter
        char saved = b[r][c];
        b[r][c] = '#';                                  // choose
        boolean found = dfs(b, w, r + 1, c, k + 1) || dfs(b, w, r - 1, c, k + 1)
                || dfs(b, w, r, c + 1, k + 1) || dfs(b, w, r, c - 1, k + 1);
        b[r][c] = saved;                                // un-choose: restore the letter
        return found;
    }

    static boolean exist(char[][] board, String w) {
        if (w.length() > board.length * board[0].length) return false;
        // copy rows: the C++ version takes the board by value, so callers' grid stays intact
        char[][] b = new char[board.length][];
        for (int i = 0; i < board.length; i++) b[i] = board[i].clone();
        for (int r = 0; r < b.length; r++)
            for (int c = 0; c < b[0].length; c++)
                if (dfs(b, w, r, c, 0)) return true;
        return false;
    }

    public static void main(String[] args) {
        char[][] board = {{'A', 'B', 'C', 'E'}, {'S', 'F', 'C', 'S'}, {'A', 'D', 'E', 'E'}};
        String[] words = {"ABCCED", "SEE", "ABCB"};
        boolean[] expected = {true, true, false};
        for (int i = 0; i < words.length; i++)
            System.out.println(words[i] + ": expected " + expected[i] + " vs got " + exist(board, words[i]));
    }
}
