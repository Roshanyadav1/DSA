// #130 Solve crossword puzzle
// Approach: extract slots (maximal runs of '-' of length >= 2, horizontal and vertical), then backtrack:
//           give each slot an unused word of equal length that agrees with crossing letters.
//           On failure erase only the cells this word wrote.
// Time: O(k! * L) worst case (heavily pruned)   Space: O(k) recursion + slot list
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

public class Solution {
    static class Slot {
        final int r, c, dr, dc, len;

        Slot(int r, int c, int dr, int dc, int len) {
            this.r = r; this.c = c; this.dr = dr; this.dc = dc; this.len = len;
        }
    }

    static class Crossword {
        char[][] g;
        String[] words;
        List<Slot> slots = new ArrayList<>();
        boolean[] used;

        void findSlots() {
            int n = g.length, m = g[0].length;
            for (int r = 0; r < n; r++)                     // horizontal runs
                for (int c = 0; c < m; ) {
                    if (g[r][c] != '-') { c++; continue; }
                    int s = c;
                    while (c < m && g[r][c] == '-') c++;
                    if (c - s >= 2) slots.add(new Slot(r, s, 0, 1, c - s));
                }
            for (int c = 0; c < m; c++)                     // vertical runs
                for (int r = 0; r < n; ) {
                    if (g[r][c] != '-') { r++; continue; }
                    int s = r;
                    while (r < n && g[r][c] == '-') r++;
                    if (r - s >= 2) slots.add(new Slot(s, c, 1, 0, r - s));
                }
        }

        boolean solve(int k) {
            if (k == slots.size()) return true;             // every slot filled
            Slot sl = slots.get(k);
            for (int w = 0; w < words.length; w++) {
                if (used[w] || words[w].length() != sl.len) continue;
                boolean fits = true;
                for (int i = 0; i < sl.len && fits; i++) {
                    char cell = g[sl.r + i * sl.dr][sl.c + i * sl.dc];
                    fits = (cell == '-' || cell == words[w].charAt(i));   // empty or matching crossing letter
                }
                if (!fits) continue;
                List<Integer> wrote = new ArrayList<>();    // indices this word filled in
                for (int i = 0; i < sl.len; i++) {
                    int rr = sl.r + i * sl.dr, cc = sl.c + i * sl.dc;
                    if (g[rr][cc] == '-') { g[rr][cc] = words[w].charAt(i); wrote.add(i); }
                }
                used[w] = true;
                if (solve(k + 1)) return true;
                used[w] = false;
                for (int i : wrote) g[sl.r + i * sl.dr][sl.c + i * sl.dc] = '-';   // undo only our letters
            }
            return false;
        }

        String[] fill(String[] grid, String list) {
            g = new char[grid.length][];
            for (int i = 0; i < grid.length; i++) g[i] = grid[i].toCharArray();
            words = list.split(";");
            slots.clear();
            findSlots();
            used = new boolean[words.length];
            solve(0);
            String[] res = new String[g.length];
            for (int i = 0; i < g.length; i++) res[i] = new String(g[i]);
            return res;
        }
    }

    public static void main(String[] args) {
        String[] grid = {"+-++++++++", "+-++++++++", "+-++++++++", "+-----++++", "+-+++-++++",
                         "+-+++-++++", "+++++-++++", "++------++", "+++++-++++", "+++++-++++"};
        String[] expected = {"+L++++++++", "+O++++++++", "+N++++++++", "+DELHI++++", "+O+++C++++",
                             "+N+++E++++", "+++++L++++", "++ANKARA++", "+++++N++++", "+++++D++++"};
        Crossword cw = new Crossword();
        String[] got = cw.fill(grid, "LONDON;DELHI;ICELAND;ANKARA");
        for (int r = 0; r < 10; r++) System.out.println("expected " + expected[r] + " vs got " + got[r]);
        System.out.println(Arrays.equals(got, expected) ? "Solved correctly" : "Mismatch!");
    }
}
