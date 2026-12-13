// #182 Flood fill algorithm
// Approach: DFS from the start pixel, repainting every 4-connected pixel of the original colour.
//           The new colour doubles as the visited marker.
// Time: O(m*n)   Space: O(m*n) recursion in the worst case
#include <bits/stdc++.h>
using namespace std;

void fill(vector<vector<int>>& img, int r, int c, int orig, int color) {
    if (r < 0 || c < 0 || r >= (int)img.size() || c >= (int)img[0].size()) return;
    if (img[r][c] != orig) return;    // different colour or already painted
    img[r][c] = color;
    fill(img, r + 1, c, orig, color); fill(img, r - 1, c, orig, color);
    fill(img, r, c + 1, orig, color); fill(img, r, c - 1, orig, color);
}

vector<vector<int>> floodFill(vector<vector<int>> image, int sr, int sc, int newColor) {
    int orig = image[sr][sc];
    if (orig == newColor) return image;   // nothing to do; also prevents infinite recursion
    fill(image, sr, sc, orig, newColor);
    return image;
}

string str(const vector<vector<int>>& g) {
    string s = "[";
    for (size_t i = 0; i < g.size(); i++) {
        s += (i ? ",[" : "[");
        for (size_t j = 0; j < g[i].size(); j++) s += (j ? "," : "") + to_string(g[i][j]);
        s += "]";
    }
    return s + "]";
}

int main() {
    vector<vector<int>> img = {{1, 1, 1}, {1, 1, 0}, {1, 0, 1}};
    cout << "expected [[2,2,2],[2,2,0],[2,0,1]] vs got " << str(floodFill(img, 1, 1, 2)) << "\n";
    vector<vector<int>> img2 = {{0, 0, 0}, {0, 0, 0}};
    cout << "expected [[0,0,0],[0,0,0]] vs got " << str(floodFill(img2, 0, 0, 0)) << "\n";
    return 0;
}
