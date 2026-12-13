// #182 Flood fill algorithm
// Approach: DFS from the start pixel, repainting every 4-connected pixel of the original colour.
//           The new colour doubles as the visited marker.
// Time: O(m*n)   Space: O(m*n) recursion in the worst case
import java.util.*;

public class Solution {
    static void fill(int[][] img, int r, int c, int orig, int color) {
        if (r < 0 || c < 0 || r >= img.length || c >= img[0].length) return;
        if (img[r][c] != orig) return;    // different colour or already painted
        img[r][c] = color;
        fill(img, r + 1, c, orig, color); fill(img, r - 1, c, orig, color);
        fill(img, r, c + 1, orig, color); fill(img, r, c - 1, orig, color);
    }

    static int[][] floodFill(int[][] in, int sr, int sc, int newColor) {
        int[][] image = new int[in.length][];       // copy: caller's image is untouched
        for (int i = 0; i < in.length; i++) image[i] = in[i].clone();
        int orig = image[sr][sc];
        if (orig == newColor) return image;   // nothing to do; also prevents infinite recursion
        fill(image, sr, sc, orig, newColor);
        return image;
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
        int[][] img = {{1, 1, 1}, {1, 1, 0}, {1, 0, 1}};
        System.out.println("expected [[2,2,2],[2,2,0],[2,0,1]] vs got " + str(floodFill(img, 1, 1, 2)));
        int[][] img2 = {{0, 0, 0}, {0, 0, 0}};
        System.out.println("expected [[0,0,0],[0,0,0]] vs got " + str(floodFill(img2, 0, 0, 0)));
    }
}
