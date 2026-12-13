// #130 Solve crossword puzzle
// Approach: extract slots (maximal runs of '-' of length >= 2, horizontal and vertical), then backtrack:
//           give each slot an unused word of equal length that agrees with crossing letters.
//           On failure erase only the cells this word wrote.
// Time: O(k! * L) worst case (heavily pruned)   Space: O(k) recursion + slot list
#include <bits/stdc++.h>
using namespace std;

struct Slot { int r, c, dr, dc, len; };

class Crossword {
    vector<string> g;
    vector<string> words;
    vector<Slot> slots;
    vector<bool> used;

    void findSlots() {
        int n = g.size(), m = g[0].size();
        for (int r = 0; r < n; r++)                     // horizontal runs
            for (int c = 0; c < m;) {
                if (g[r][c] != '-') { c++; continue; }
                int s = c;
                while (c < m && g[r][c] == '-') c++;
                if (c - s >= 2) slots.push_back({r, s, 0, 1, c - s});
            }
        for (int c = 0; c < m; c++)                     // vertical runs
            for (int r = 0; r < n;) {
                if (g[r][c] != '-') { r++; continue; }
                int s = r;
                while (r < n && g[r][c] == '-') r++;
                if (r - s >= 2) slots.push_back({s, c, 1, 0, r - s});
            }
    }

    bool solve(size_t k) {
        if (k == slots.size()) return true;             // every slot filled
        const Slot& sl = slots[k];
        for (size_t w = 0; w < words.size(); w++) {
            if (used[w] || (int)words[w].size() != sl.len) continue;
            bool fits = true;
            for (int i = 0; i < sl.len && fits; i++) {
                char cell = g[sl.r + i * sl.dr][sl.c + i * sl.dc];
                fits = (cell == '-' || cell == words[w][i]);   // empty or matching crossing letter
            }
            if (!fits) continue;
            vector<int> wrote;                          // indices this word filled in
            for (int i = 0; i < sl.len; i++) {
                char& cell = g[sl.r + i * sl.dr][sl.c + i * sl.dc];
                if (cell == '-') { cell = words[w][i]; wrote.push_back(i); }
            }
            used[w] = true;
            if (solve(k + 1)) return true;
            used[w] = false;
            for (int i : wrote) g[sl.r + i * sl.dr][sl.c + i * sl.dc] = '-';   // undo only our letters
        }
        return false;
    }

public:
    vector<string> fill(vector<string> grid, const string& list) {
        g = grid;
        words.clear();
        stringstream ss(list);
        for (string w; getline(ss, w, ';');) words.push_back(w);
        slots.clear();
        findSlots();
        used.assign(words.size(), false);
        solve(0);
        return g;
    }
};

int main() {
    vector<string> grid = {"+-++++++++", "+-++++++++", "+-++++++++", "+-----++++", "+-+++-++++",
                           "+-+++-++++", "+++++-++++", "++------++", "+++++-++++", "+++++-++++"};
    vector<string> expected = {"+L++++++++", "+O++++++++", "+N++++++++", "+DELHI++++", "+O+++C++++",
                               "+N+++E++++", "+++++L++++", "++ANKARA++", "+++++N++++", "+++++D++++"};
    Crossword cw;
    auto got = cw.fill(grid, "LONDON;DELHI;ICELAND;ANKARA");
    for (int r = 0; r < 10; r++) cout << "expected " << expected[r] << " vs got " << got[r] << "\n";
    cout << (got == expected ? "Solved correctly\n" : "Mismatch!\n");
    return 0;
}
